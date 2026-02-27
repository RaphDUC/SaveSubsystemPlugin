// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "SaveableInterface.generated.h"

// This class does not need to be modified.
UINTERFACE()
class USaveableInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * Interface for actors that need to be saved by the SaveGameSubsystem.
 * Implement this interface to hook into the Save/Load process.
 */
class SAVESUBSYSTEMPLUGIN_API ISaveableInterface
{
	GENERATED_BODY()

public:
	/** 
	 * Called just BEFORE the actor is saved.
	 * Use this event to update any variables that need to be stored (e.g., current health, ammo).
	 */
	UFUNCTION(BlueprintNativeEvent, Category = "SaveGame")
	void OnBeforeSave();

	/** 
	 * Called just AFTER the actor has been loaded and its variables restored.
	 * Use this event to re-apply logic based on loaded data (e.g., update UI, equip weapon).
	 */
	UFUNCTION(BlueprintNativeEvent, Category = "SaveGame")
	void OnAfterLoad();
};
