// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "GenericProgressionSaveGame.h"
#include "SaveGameSubsystem.generated.h"

/**
 * Subsystem to handle Save/Load operations automatically for actors implementing ISaveableInterface.
 * It supports synchronous and asynchronous saving, as well as an Auto-Save feature.
 */
UCLASS()
class SAVESUBSYSTEMPLUGIN_API USaveGameSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
	
public:
	/**
	 * Saves the game synchronously to the specified slot.
	 * Warning: This may freeze the game for a moment if there are many objects.
	 * @param SlotName - The name of the save file.
	 */
	UFUNCTION(BlueprintCallable, Category = "SaveSystem")
	void SaveGame(FString SlotName);

	/**
	 * Saves the game asynchronously to the specified slot.
	 * Recommended for gameplay to avoid hitches.
	 * @param SlotName - The name of the save file.
	 */
	UFUNCTION(BlueprintCallable, Category = "SaveSystem")
	void SaveGameAsync(FString SlotName);

	/**
	 * Loads the game from the specified slot.
	 * It destroys existing Saveable actors and respawns them from the save data.
	 * @param SlotName - The name of the save file to load.
	 */
	UFUNCTION(BlueprintCallable, Category = "SaveSystem")
	void LoadGame(FString SlotName);

	/**
	 * Performs a quick save to a default slot named "QuickSaveSlot".
	 */
	UFUNCTION(BlueprintCallable, Category = "SaveSystem")
	void QuickSave();

	/**
	 * Loads the game from the default "QuickSaveSlot".
	 */
	UFUNCTION(BlueprintCallable, Category = "SaveSystem")
	void QuickLoad();

	/**
	 * Enables or disables the Auto-Save feature.
	 * @param bEnabled - If true, the game will automatically save every AutoSaveIntervalSeconds.
	 */
	UFUNCTION(BlueprintCallable, Category = "SaveSystem")
	void SetAutoSaveEnabled(bool bEnabled);

protected:
	/** Initializes the subsystem. */
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	
	/** Cleans up the subsystem (stops timers). */
	virtual void Deinitialize() override;

private:
	/** Default slot name for quick saves. */
	const FString QuickSaveSlotName = "QuickSaveSlot";
    
	/** Default slot name for auto saves. */
	const FString AutoSaveSlotName = "AutoSaveSlot";

	/** Handle for the auto-save timer. */
	UPROPERTY()
	FTimerHandle AutoSaveTimerHandle;

	/** Time interval in seconds between auto-saves. Default is 300s (5 minutes). */
	UPROPERTY(EditAnywhere, Category = "SaveSystem")
	float AutoSaveIntervalSeconds = 300.0f; // 5 minutes default

	/** Internal function called by the timer to trigger an async save. */
	void PerformAutoSave();
	
	/** Callback function called when an async save operation finishes. */
	void OnAsyncSaveFinished(const FString& SlotName, const int32 UserIndex, bool bSuccess);
};