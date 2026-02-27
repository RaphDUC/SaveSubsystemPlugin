// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "GenericProgressionSaveGame.generated.h"

/**
 * Structure containing all the data required to respawn and restore an actor.
 */
USTRUCT(BlueprintType)
struct FActorSaveData
{
	GENERATED_BODY()

	/** The name of the actor in the world (used to try and match existing actors). */
	UPROPERTY()
	FName ActorName;

	/** The class of the actor to spawn if it doesn't exist. */
	UPROPERTY()
	UClass* ActorClass;

	/** Position, Rotation, and Scale of the actor. */
	UPROPERTY()
	FTransform Transform;

	/** 
	 * Binary data containing the serialized variables of the actor.
	 * Only variables marked with "SaveGame" in Blueprint/C++ are stored here.
	 */
	UPROPERTY()
	TArray<uint8> SerializedData;
};

/**
 * The SaveGame object that holds the state of the world.
 * It contains a list of all saved actors.
 */
UCLASS()
class SAVESUBSYSTEMPLUGIN_API UGenericProgressionSaveGame : public USaveGame
{
	GENERATED_BODY()
public:
	/** List of all actors that were saved in this session. */
	UPROPERTY()
	TArray<FActorSaveData> SavedActors;
};
