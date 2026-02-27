// Fill out your copyright notice in the Description page of Project Settings.


#include "SaveGameSubsystem.h"

#include "SaveableInterface.h"
#include "Serialization/ObjectAndNameAsStringProxyArchive.h"
#include "GameFramework/Actor.h"
#include "Kismet/GameplayStatics.h" // Ajout manquant pour DoesSaveGameExist et autres
#include "Engine/World.h" // Ajout manquant pour GetWorld()
#include "TimerManager.h"

void USaveGameSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	// Start auto-save by default is optional.
	// You can uncomment this or call SetAutoSaveEnabled(true) from Blueprint/GameInstance.
	// SetAutoSaveEnabled(true); 
}

void USaveGameSubsystem::Deinitialize()
{
	// Ensure we don't crash if the world is already gone during shutdown.
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(AutoSaveTimerHandle);
	}
	Super::Deinitialize();
}

void USaveGameSubsystem::SetAutoSaveEnabled(bool bEnabled)
{
	UWorld* World = GetWorld();
	if (!World) return;

	if (bEnabled)
	{
		if (!World->GetTimerManager().IsTimerActive(AutoSaveTimerHandle))
		{
			// Set a looping timer for auto-saving
			World->GetTimerManager().SetTimer(AutoSaveTimerHandle, this, &USaveGameSubsystem::PerformAutoSave, AutoSaveIntervalSeconds, true);
		}
	}
	else
	{
		World->GetTimerManager().ClearTimer(AutoSaveTimerHandle);
	}
}

void USaveGameSubsystem::PerformAutoSave()
{
	SaveGameAsync(AutoSaveSlotName);
}

void USaveGameSubsystem::SaveGame(FString SlotName)
{
	// Create the SaveGame object instance
	if (UGenericProgressionSaveGame* SaveGameObject = Cast<UGenericProgressionSaveGame>(UGameplayStatics::CreateSaveGameObject(UGenericProgressionSaveGame::StaticClass())))
	{
		// 1. Find all actors in the world that implement USaveableInterface
		TArray<AActor*> SaveableActors;
		UGameplayStatics::GetAllActorsWithInterface(GetWorld(), USaveableInterface::StaticClass(), SaveableActors);

		for (AActor* Actor : SaveableActors)
		{
			// Notify the actor that we are about to save (updates variables)
			ISaveableInterface::Execute_OnBeforeSave(Actor);

			FActorSaveData Data;
            // Store the Class so we can respawn it later
			Data.ActorName = Actor->GetFName();
			Data.ActorClass = Actor->GetClass();
			Data.Transform = Actor->GetTransform();

			// Serialize variables marked with "SaveGame"
			FMemoryWriter MemoryWriter(Data.SerializedData, true);
			// FObjectAndNameAsStringProxyArchive is essential: it uses the SaveGame flag metadata
			FObjectAndNameAsStringProxyArchive Ar(MemoryWriter, true);
			Ar.ArIsSaveGame = true; // IMPORTANT: Only store properties with the SaveGame flag
			
			Actor->Serialize(Ar);

			SaveGameObject->SavedActors.Add(Data);
		}

		// Write to disk synchronously
		UGameplayStatics::SaveGameToSlot(SaveGameObject, SlotName, 0);
		UE_LOG(LogTemp, Log, TEXT("Game Saved to Slot: %s"), *SlotName);
	}
}

void USaveGameSubsystem::SaveGameAsync(FString SlotName)
{
	UGenericProgressionSaveGame* SaveGameObject = Cast<UGenericProgressionSaveGame>(UGameplayStatics::CreateSaveGameObject(UGenericProgressionSaveGame::StaticClass()));
	if (!SaveGameObject) return;

	// Data collection must happen on the GameThread
	TArray<AActor*> SaveableActors;
	UGameplayStatics::GetAllActorsWithInterface(GetWorld(), USaveableInterface::StaticClass(), SaveableActors);

	for (AActor* Actor : SaveableActors)
	{
		ISaveableInterface::Execute_OnBeforeSave(Actor);

		FActorSaveData Data;
		Data.ActorName = Actor->GetFName();
		Data.ActorClass = Actor->GetClass();
		Data.Transform = Actor->GetTransform();

		FMemoryWriter MemoryWriter(Data.SerializedData, true);
		FObjectAndNameAsStringProxyArchive Ar(MemoryWriter, true);
		Ar.ArIsSaveGame = true;
		
		Actor->Serialize(Ar);

		SaveGameObject->SavedActors.Add(Data);
	}

	// Write to disk asynchronously
	FAsyncSaveGameToSlotDelegate SavedDelegate;
	SavedDelegate.BindUObject(this, &USaveGameSubsystem::OnAsyncSaveFinished);
	UGameplayStatics::AsyncSaveGameToSlot(SaveGameObject, SlotName, 0, SavedDelegate);
}

void USaveGameSubsystem::OnAsyncSaveFinished(const FString& SlotName, const int32 UserIndex, bool bSuccess)
{
	if (bSuccess)
	{
		UE_LOG(LogTemp, Log, TEXT("Async Save SUCCESS: %s"), *SlotName);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("Async Save FAILED: %s"), *SlotName);
	}
}

void USaveGameSubsystem::LoadGame(FString SlotName)
{
    // Check if save file exists
	if (!UGameplayStatics::DoesSaveGameExist(SlotName, 0)) return;

	UGenericProgressionSaveGame* SaveGameObject = Cast<UGenericProgressionSaveGame>(UGameplayStatics::LoadGameFromSlot(SlotName, 0));
	if (!SaveGameObject) return;

	// 1. Destroy existing actors that should be loaded
    // Note: This is an aggressive method to avoid duplicates.
    // IMPROVEMENT: Logic to update existing actors instead of respawning could be added here.
	TArray<AActor*> ExistingActors;
	UGameplayStatics::GetAllActorsWithInterface(GetWorld(), USaveableInterface::StaticClass(), ExistingActors);
	
	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);

	for (AActor* Actor : ExistingActors)
	{
		// Don't destroy the Player Pawn, we will just update it
		if (Actor == PlayerPawn) continue; 
		
		Actor->Destroy();
	}

	// 2. Respawn actors from save data
	FActorSpawnParameters SpawnParams;
    SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	for (const FActorSaveData& Data : SaveGameObject->SavedActors)
	{
		if (!Data.ActorClass) continue;

		AActor* ActorToLoad = nullptr;

		// Special case: The Player
		if (PlayerPawn && PlayerPawn->GetClass() == Data.ActorClass)
		{
			// If it's the player, reuse the existing instance
			ActorToLoad = PlayerPawn;
			// Teleport to saved location
			ActorToLoad->SetActorTransform(Data.Transform, false, nullptr, ETeleportType::TeleportPhysics);
		}
		else
		{
			// Normal case: Spawn new actor
			ActorToLoad = GetWorld()->SpawnActor<AActor>(Data.ActorClass, Data.Transform, SpawnParams);
		}
		
		if (ActorToLoad)
		{
			// Inject serialization data back into variables
			FMemoryReader MemoryReader(Data.SerializedData, true);
			FObjectAndNameAsStringProxyArchive Ar(MemoryReader, true);
			Ar.ArIsSaveGame = true; // Only reads properties marked with SaveGame
			
			ActorToLoad->Serialize(Ar);
            
            // Notify the actor that loading is complete
			if (ActorToLoad->Implements<USaveableInterface>())
			{
				ISaveableInterface::Execute_OnAfterLoad(ActorToLoad);
			}
		}
	}
	
	UE_LOG(LogTemp, Log, TEXT("Game Loaded from Slot: %s"), *SlotName);
}

void USaveGameSubsystem::QuickSave()
{
	SaveGame(QuickSaveSlotName);
}

void USaveGameSubsystem::QuickLoad()
{
	// Load directly from the current world state.
	// This involves destroying current actors and spawning saved ones.
	LoadGame(QuickSaveSlotName);
}
