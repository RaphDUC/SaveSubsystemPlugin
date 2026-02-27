# Save Subsystem Plugin

> [🇬🇧 English Version](#english-version) | [🇫🇷 Version Française](#version-française)

---

<a name="english-version"></a>
## 🇬🇧 English Version

**SaveSubsystemPlugin** is a robust, automated Save/Load system for Unreal Engine. It allows you to save the state of any actor simply by implementing an interface and marking variables with the "SaveGame" flag. It supports synchronous and asynchronous saving, as well as an Auto-Save feature.

## Key Features

*   **Zero-Boilerplate Saving**: Just mark variables as `SaveGame` in Blueprint or C++, and the system handles the serialization automatically.
*   **Interface Driven**: Any actor can become saveable by implementing `ISaveableInterface`.
*   **Auto-Save System**: Configurable timer to automatically save the game in the background.
*   **Async Support**: Avoids game freezes by performing heavy serialization and file writing on a separate thread (where possible) or frame-distributed.
*   **Dynamic World State**: Handles respawning of destroyed actors and restoring their transform and state upon loading.

---

## Classes Overview

### 1. USaveGameSubsystem
The core manager that handles the saving and loading logic. It exists as a **GameInstance Subsystem**, so it persists across level changes.

**Functions:**
*   `SaveGame(SlotName)`: Saves the current state of all Saveable actors to disk (Synchronous).
*   `SaveGameAsync(SlotName)`: Same as above but runs asynchronously to prevent hitches.
*   `LoadGame(SlotName)`: Destroys current Saveable actors and respawns them from the save file.
*   `QuickSave() / QuickLoad()`: Helpers for a default "QuickSaveSlot".
*   `SetAutoSaveEnabled(bool)`: Starts or stops the auto-save timer.

### 2. ISaveableInterface
Implement this interface on any Actor (Player, Chest, Enemy) you want to persist.

**Events:**
*   `OnBeforeSave`: Called just before writing to disk. Use this to update variables (e.g., store current health into a variable).
*   `OnAfterLoad`: Called just after reading from disk. Use this to restore state (e.g., set health bar UI from the loaded health variable).

---

## How To Use

### Step 1: Prepare your Actor (e.g., BP_Player)
1.  Open your Actor Blueprint.
2.  Go to **Class Settings** -> **Interfaces**.
3.  Add **Saveable Interface**.
4.  Identify the variables you want to save (e.g., `Health`, `Ammo`, `Inventory`).
5.  In the **Details** panel for each variable, expand "Advanced" and check **Save Game**.

### Step 2: Saving the Game
1.  In your Pause Menu or Interaction logic, get the **Save Game Subsystem**.
2.  Call **Save Game Async**.
3.  Provide a slot name (e.g., "MySaveSlot").

### Step 3: Loading the Game
1.  In your Main Menu, get the **Save Game Subsystem**.
2.  Call **Load Game**.
3.  Provide the same slot name.
    *   *Note*: This will destroy existing actors of the same class and respawn them with their saved data.

### Step 4: Auto-Save
1.  In your Game Mode or Level Blueprint `BeginPlay`:
2.  Get the **Save Game Subsystem**.
3.  Call **Set Auto Save Enabled (True)**.
4.  (Optional) Configure the interval in the Subsystem properties (C++ only currently, or exposed via BP if modified).

---

## C++ Usage Example

**Making a variable saveable:**
```cpp
UPROPERTY(EditAnywhere, BlueprintReadWrite, SaveGame) // <--- The Magic Flag
int32 AmmoCount;
```

**Triggering a Save:**
```cpp
if (USaveGameSubsystem* SaveSys = GetGameInstance()->GetSubsystem<USaveGameSubsystem>())
{
    SaveSys->SaveGameAsync("Slot_01");
}
```

## Installation

1.  Copy the `SaveSubsystemPlugin` folder into your project's `Plugins` directory.
2.  Regenerate project files.
3.  Enable the plugin in **Edit -> Plugins**.
4.  Restart Unreal Engine.

---

<a name="version-française"></a>
## 🇫🇷 Version Française

**SaveSubsystemPlugin** est un système de Sauvegarde/Chargement robuste et automatisé pour Unreal Engine. Il vous permet de sauvegarder l'état de n'importe quel acteur simplement en implémentant une interface et en marquant les variables avec le flag "SaveGame". Il supporte la sauvegarde synchrone, asynchrone, et une fonctionnalité d'Auto-Save.

### Fonctionnalités Clés

*   **Sauvegarde sans effort** : Marquez juste les variables comme `SaveGame` en Blueprint ou C++, et le système gère la sérialisation automatiquement.
*   **Piloté par Interface** : N'importe quel acteur peut devenir sauvegardable en implémentant `ISaveableInterface`.
*   **Système Auto-Save** : Timer configurable pour sauvegarder automatiquement le jeu en arrière-plan.
*   **Support Asynchrone** : Évite les gels du jeu en effectuant la sérialisation lourde et l'écriture fichier de manière asynchrone.
*   **État du Monde Dynamique** : Gère le respawn des acteurs détruits et la restauration de leur transform et état au chargement.

---

### Aperçu des Classes

#### 1. USaveGameSubsystem
Le gestionnaire central qui s'occupe de la logique de sauvegarde et chargement. Il existe en tant que **GameInstance Subsystem**, donc il persiste à travers les changements de niveaux.

**Fonctions :**
*   `SaveGame(SlotName)` : Sauvegarde l'état actuel de tous les acteurs Saveable sur le disque (Synchrone).
*   `SaveGameAsync(SlotName)` : Idem mais s'exécute de manière asynchrone pour éviter les saccades.
*   `LoadGame(SlotName)` : Détruit les acteurs Saveable actuels et les respawn à partir du fichier de sauvegarde.
*   `QuickSave() / QuickLoad()` : Fonctions d'aide pour un slot par défaut "QuickSaveSlot".
*   `SetAutoSaveEnabled(bool)` : Démarre ou arrête le timer d'auto-save.

#### 2. ISaveableInterface
Implémentez cette interface sur tout Acteur (Joueur, Coffre, Ennemi) que vous voulez persister.

**Événements :**
*   `OnBeforeSave` : Appelé juste avant l'écriture sur disque. Utilisez ceci pour mettre à jour les variables (ex: stocker la vie actuelle dans une variable).
*   `OnAfterLoad` : Appelé juste après la lecture du disque. Utilisez ceci pour restaurer l'état (ex: mettre à jour l'UI de barre de vie depuis la variable chargée).

---

### Mode d'Emploi

#### Étape 1 : Préparer votre Acteur (ex: BP_Player)
1.  Ouvrez votre Blueprint d'Acteur.
2.  Allez dans **Class Settings** -> **Interfaces**.
3.  Ajoutez **Saveable Interface**.
4.  Identifiez les variables que vous voulez sauvegarder (ex: `Health`, `Ammo`, `Inventory`).
5.  Dans le panneau **Details** de chaque variable, développez "Advanced" et cochez **Save Game**.

#### Étape 2 : Sauvegarder le Jeu
1.  Dans votre Menu Pause ou logique d'interaction, récupérez le **Save Game Subsystem**.
2.  Appelez **Save Game Async**.
3.  Fournissez un nom de slot (ex: "MySaveSlot").

#### Étape 3 : Charger le Jeu
1.  Dans votre Menu Principal, récupérez le **Save Game Subsystem**.
2.  Appelez **Load Game**.
3.  Fournissez le même nom de slot.
    *   *Note* : Cela détruira les acteurs existants de la même classe et les fera réapparaître avec leurs données sauvegardées.

#### Étape 4 : Auto-Save
1.  Dans votre Game Mode ou Level Blueprint `BeginPlay` :
2.  Récupérez le **Save Game Subsystem**.
3.  Appelez **Set Auto Save Enabled (True)**.

---

### Exemple d'Utilisation C++

**Rendre une variable sauvegardable :**
```cpp
UPROPERTY(EditAnywhere, BlueprintReadWrite, SaveGame) // <--- Le Flag Magique
int32 AmmoCount;
```

**Déclencher une Sauvegarde :**
```cpp
if (USaveGameSubsystem* SaveSys = GetGameInstance()->GetSubsystem<USaveGameSubsystem>())
{
    SaveSys->SaveGameAsync("Slot_01");
}
```

### Installation

1.  Copiez le dossier `SaveSubsystemPlugin` dans le répertoire `Plugins` de votre projet.
2.  Régénérez les fichiers du projet.
3.  Activez le plugin dans **Edit -> Plugins**.
4.  Redémarrez Unreal Engine.
