// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "Modules/ModuleManager.h"

/**
 * The module class for the SaveSubsystemPlugin.
 * Handles module startup and shutdown.
 */
class FSaveSubsystemPluginModule : public IModuleInterface
{
public:

	/** IModuleInterface implementation */
	
	/**
	 * Called when the module is loaded into memory.
	 */
	virtual void StartupModule() override;

	/**
	 * Called when the module is unloading.
	 */
	virtual void ShutdownModule() override;
};
