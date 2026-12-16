# Silent Radio Tower

<img width="1278" height="768" alt="SilentRadioTowerThumbnail" src="https://github.com/user-attachments/assets/226f3e2a-d839-42c4-8651-e7a4429c8445" />


A first-person horror project built around tuning strange signal equipment. Explore, solve hands-on machine puzzles, and follow a quest chain while enemy awareness and tag-triggered scares add pressure.

---

## About the Game

The project combines a first-person character with equipment-focused interactions: a generator four-button puzzle, a randomized Morse-light/code puzzle, a satellite valve alignment, and a signal-wave tuning knob. Completing interactions advances a data-table quest chain; the code also includes enemy awareness and several types of jumpscare trigger.

---

## Player Mechanics

### Generator and Lighting

<img width="426" height="240" alt="Blackout Light" src="https://github.com/user-attachments/assets/ceedaeaf-13dd-4846-b931-2e52fec62635" />

Noted: Light blackout when first starting the quest (which interact with morse code machine)

<img width="426" height="240" alt="Activate Light" src="https://github.com/user-attachments/assets/a653a02a-3236-44dd-94f2-a160b42b2a9d" />

**Overview:** Complete the generator interaction by pressing all four of its configured buttons. Its completion and quest state are connected to the world's light-update system.

**Technical Implementation:**
- [`AGeneratorMachine::Interactable_Implementation`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/Private/GeneratorMachine.cpp#L38) sets up machine input; [`OnMouseClicked`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/Private/GeneratorMachine.cpp#L60) traces the cursor to identify a button.
- [`AGeneratorMachine::CheckButtons`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/Private/GeneratorMachine.cpp#L80) records presses on its four button mesh components and ignores a button that has already been pressed during the current attempt.
- When all four have been pressed, `CheckButtons` resets the button flags, broadcasts `OnUpdateLight(true)` through [`UWorldSystem`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/Public/WorldSystem.h), completes its `UQuestComponent` quest, and exits the focused interaction.
- [`AGeneratorMachine::OnQuestStarted`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/Private/GeneratorMachine.cpp#L119) broadcasts `OnUpdateLight(false)` when the matching quest starts. [`ALightBase::ToggleLight`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/Private/LightBase.cpp#L84) applies light-visibility updates.

### Morse Code Puzzle

<img width="426" height="240" alt="Morse Code" src="https://github.com/user-attachments/assets/f27c2349-afc6-4d34-8bf5-b7b5307974f9" />

**Overview:** Read timed Morse signals from the machine's light and audio cues, enter the three-digit objective using its controls, and confirm the code.

**Technical Implementation:**
- [`AMorseCode::BeginPlay`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/Private/MorseCode.cpp#L52) initializes the machine, and [`RandomizeMorseCode`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/Private/MorseCode.cpp#L74) randomizes its code objective. The display is provided by [`UMorseCodeNumberWidget`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/Public/MorseCodeNumberWidget.h).
- [`AMorseCode::ActivateMorseLight`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/Private/MorseCode.cpp#L178) plays the configured audio cue and steps through the dot/dash sequence, showing the light for the corresponding short or long beep duration. [`DeactivateMorseLight`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/Private/MorseCode.cpp#L233) advances the sequence.
- [`AMorseCode::UpdateDigit`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/Private/MorseCode.cpp#L151) cycles each displayed digit from 0 to 9. [`CheckCorrectCode`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/Private/MorseCode.cpp#L241) compares the entered values with the objective.
- A correct code calls [`UQuestComponent::CompletedQuest`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/Private/QuestComponent.cpp#L40) and exits the focused interaction.

### Satellite Valve and Signal Tuning

<img width="426" height="240" alt="Signal Wave Satellite" src="https://github.com/user-attachments/assets/ed1fb548-3cdb-454e-8ef5-016fdd4eb6d5" />

<img width="426" height="240" alt="Signal Wave Knob Rotation" src="https://github.com/user-attachments/assets/6cd26469-2b48-4217-9043-93d6dae27839" />

**Overview:** Adjust a satellite valve or signal-wave knob until it reaches its current target rotation.

**Technical Implementation:**
- [`ASatelite::Interactable_Implementation`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/Private/Satelite.cpp#L30) binds its configured valve-rotation input. [`OnQuestStarted`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/Private/Satelite.cpp#L66) chooses a target rotation for the matching quest, and [`RotateValve`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/Private/Satelite.cpp#L44) completes the quest when the valve reaches it.
- [`ASignalWave::Interactable_Implementation`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/Private/SignalWave.cpp#L35) binds the knob-rotation input; [`RandomRotationObjective`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/Private/SignalWave.cpp#L50) chooses its target and [`RotateKnob`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/Private/SignalWave.cpp#L61) checks for a match.
- Both actors share the [`APuzzleInteractables`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/Private/PuzzleInteractables.cpp#L36) focus-and-exit flow and use [`UQuestComponent`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/Public/QuestComponent.h) to report completion.

### Enemy Awareness and Jumpscares

<img width="426" height="240" alt="Spotted Enemy" src="https://github.com/user-attachments/assets/73c8f3ed-35da-41c9-9e44-483c0198b994" />

Noted: When player spotted the enemy

<img width="426" height="240" alt="Sneak Behind Player" src="https://github.com/user-attachments/assets/64e29386-a147-4f36-9e82-00da70d603ca" />

Noted: Enemy sneaking behind player

**Overview:** The project includes blackboard-driven enemy awareness and vision-, collision-, and sound-triggered scare actors.

**Technical Implementation:**
- [`AEnemyBase::Tick`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/Private/EnemyBase.cpp#L33) reads blackboard state and marks the player spotted when its gaze check is enabled and the player's forward direction meets the configured threshold. [`UBTService_CheckPlayerGaze`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/Private/BTService_CheckPlayerGaze.cpp#L16) enables that check while its behavior-tree state is active.
- Custom Behavior Tree nodes update player location ([`UBTService_GettingPlayerLocation`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/Private/BTService_GettingPlayerLocation.cpp#L9)), toggle gaze checks ([`UBTService_CheckPlayerGaze`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/Private/BTService_CheckPlayerGaze.cpp#L16)), start a sneak timer ([`UBTTask_StartSneakTimer`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/Private/BTTask_StartSneakTimer.cpp#L7)), reset a boolean key ([`UBTTask_ResetBooleanKey::ExecuteTask`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/Private/BTTask_ResetBooleanKey.cpp#L8)), and teleport an enemy to a configured hiding location ([`UBTTask_TeleportToHiding`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/Private/BTTask_TeleportToHiding.cpp#L12)).
- [`AJumpscareTrigger`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/Private/JumpscareTrrigger.cpp#L39) supports vision, collision, and sound trigger types. [`Preload`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/Private/JumpscareTrrigger.cpp#L139) asynchronously loads configured assets; the trigger can then play a Level Sequence, sound, or physics-enabled object scare.
- A jumpscare can preload from a player overlap or subscribe to [`UQuestSubSystem::OnCheckJumpscare`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/Public/QuestSubSystem.h) and preload when its configured quest tag is reported ([`QuestPreLoad`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/Private/JumpscareTrrigger.cpp#L129)).

---

## Game Systems

### Quest Progression

<img width="426" height="240" alt="Door Required Key" src="https://github.com/user-attachments/assets/e8c628e5-50d4-43e0-973b-c8241eb3e9e2" />

**Overview:** A data-table quest chain coordinates puzzle requirements, quest descriptions, completion, and quest-triggered callbacks.

**Technical Implementation:**
- At startup, [`AHorrorGamePlayerController::BeginPlay`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/HorrorGamePlayerController.cpp#L26) asks [`UQuestSubSystem::StartQuest`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/Private/QuestSubSystem.cpp#L20) to start the `Quest.Test` tag.
- [`UQuestSubSystem::Initialize`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/Private/QuestSubSystem.cpp#L8) loads `GlobalQuestTable` from `UGameSettings`. `Config/DefaultGame.ini` points this setting to `/Game/Blueprint/Datas/DT_Quest`.
- `UQuestSubSystem::StartQuest` broadcasts `OnQuestStarted` and `OnUpdateQuest`; [`UQuestWidget::NativeConstruct`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/Private/QuestWidget.cpp#L10) subscribes, and [`InitializeQuest`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/Private/QuestWidget.cpp#L23) displays the row's name and description.
- [`UQuestComponent::RequiredQuest`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/Private/QuestComponent.cpp#L47) gates interaction on a required tag; [`CompletedQuest`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/Private/QuestComponent.cpp#L40) submits completion, and [`QuestPreLoad`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/Private/QuestComponent.cpp#L63) can asynchronously load a mesh when its configured quest starts.
- [`UQuestSubSystem::CompletedQuest`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/Private/QuestSubSystem.cpp#L42) validates the active tag, records it as finished, broadcasts `OnCheckJumpscare`, and starts the row's `NextQuest`.
  
---

## Controls

Gameplay scripts bind these Enhanced Input **action identifiers**. Physical keyboard and mouse keys are configured in the `.uasset` mapping contexts, not in `Config/DefaultInput.ini` or the C++ bindings. These assets are stored with Git LFS; open them in Unreal Editor to confirm or change their key assignments.

| Input action | In-game action | Implementation |
| --- | --- | --- |
| `IA_Move` | Move the first-person character | [`MoveInput`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/HorrorGameCharacter.cpp#L108) |
| `IA_Look`, `IA_MouseLook` | Look / aim | [`LookInput`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/HorrorGameCharacter.cpp#L118) |
| `IA_Jump` | Jump | [`DoJumpStart`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/HorrorGameCharacter.cpp#L148) / [`DoJumpEnd`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/HorrorGameCharacter.cpp#L154) |
| `IA_Interact` | Trace and interact with the targeted actor | [`Interact`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/HorrorGameCharacter.cpp#L161) |
| `IA_TogglePauseMenu` | Open or close the pause menu | [`TogglePauseMenu`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/HorrorGamePlayerController.cpp#L154) |
| `IA_ExitInteraction` | Leave the focused puzzle interaction | [`UnInteractingMode`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/HorrorGamePlayerController.cpp#L223) |
| `IA_ButtonInteract` | Click puzzle-machine controls | [`AGeneratorMachine`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/Private/GeneratorMachine.cpp#L38), [`AMorseCode`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/Private/MorseCode.cpp#L83) |
| `IA_KnobRotation` | Rotate the signal-wave knob | [`ASignalWave`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/Private/SignalWave.cpp#L35) |
| `IA_ValveRotation` | Rotate the satellite valve | [`ASatelite`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/Private/Satelite.cpp#L30) |
| `SprintAction` | Sprint and recover stamina | [`AHorrorCharacter::SetupPlayerInputComponent`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/Variant_Horror/HorrorCharacter.cpp#L49) |

Action assets live under `Content/Input/Actions/`; mapping contexts include `IMC_Default`, `IMC_MouseLook`, and `IMC_ExitInteraction`. Input properties are assigned by the corresponding Unreal assets. The C++ horror variant also binds a sprint action, but its physical key is asset-configured as well.

---

## Tech Stack

- **Engine:** Unreal Engine 5.8 ([`HorrorGame.uproject`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/HorrorGame.uproject))
- **Languages:** C++ gameplay code; C# Unreal Build Tool module and target rules
- **Engine modules:** Enhanced Input, UMG/Slate, AIModule, Gameplay Tags, StateTree, GameplayStateTree, Level Sequence, and Movie Scene, alongside core Unreal modules ([`HorrorGame.Build.cs`](https://github.com/ItsShahhh/SilentRadioTower/blob/main/Source/HorrorGame/HorrorGame.Build.cs)).
- **Enabled plugins:** `ModelingToolsEditorMode` (Editor only), `StateTree`, and `GameplayStateTree`.
- **Third-party libraries:** No separately vendored third-party runtime libraries are declared in the project or module build rules.

## Project Structure

```text
Config/                         Unreal Engine, input, gameplay-tag, and game settings
Content/
  Blueprint/                     Game Blueprints, data tables, UI, materials, and meshes
  FirstPerson/                   First-person template character, game mode, and level
  Input/                         Enhanced Input actions and mapping contexts
  LevelPrototyping/              Prototype meshes, materials, and interactables
  Variant_Horror/                Horror variant assets and level
  Variant_Shooter/               Shooter variant assets and level
  Characters/                    Character meshes, materials, rigs, and animations
  Weapons/                       Weapon assets
  __ExternalActors__/            World-partition external actor data
  __ExternalObjects__/           World-partition external object data
Source/HorrorGame/
  Public/                        Shared interfaces, components, settings, and data types
  Private/                       Puzzle, quest, world, UI, and AI implementations
  Variant_Horror/                Horror character, controller, game mode, and UI
  Variant_Shooter/               Shooter sample, AI, weapons, and UI
HorrorGame.uproject              Unreal project and enabled plugins
```

Gameplay logic is primarily in `Source/HorrorGame`; the `.uasset` Blueprints and `.umap` levels in `Content` provide the configured actors, UI, input mappings, and scenes. The configured editor and game startup map is `/Game/FirstPerson/Lvl_FirstPerson`.
