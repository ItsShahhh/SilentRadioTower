# Silent Radio Tower

[![Unreal Engine](https://img.shields.io/badge/Unreal%20Engine-5.8-313131?logo=unrealengine)](https://www.unrealengine.com/)
[![C++](https://img.shields.io/badge/C%2B%2B-gameplay-00599C?logo=cplusplus)](https://isocpp.org/)
[![C#](https://img.shields.io/badge/C%23-build%20rules-68217A?logo=csharp)](https://learn.microsoft.com/dotnet/csharp/)

![Gameplay Preview](docs/gameplay-preview.gif)

![Core Mechanic Demo](docs/mechanic-showcase.gif)

A first-person horror project built around restoring and tuning strange signal equipment. Explore, solve hands-on machine puzzles, and follow a quest chain while enemy awareness and tag-triggered scares add pressure.

## About the Game

The project combines a first-person character with equipment-focused interactions: a generator four-button puzzle, a randomized Morse-light/code puzzle, a satellite valve alignment, and a signal-wave tuning knob. Completing interactions advances a data-table quest chain; the code also includes enemy awareness and several types of jumpscare trigger.

The implemented objective is progression through the quest rows configured in `DT_Quest`. The repository does not define a hard-coded ending or a separate “restore the tower” win state.

## Connected Mechanics & Code Architecture

### First-person exploration and interaction

![Interaction Flow](docs/interaction-flow.gif)

`AHorrorGameCharacter` binds Enhanced Input actions for movement, looking, jumping, and interaction. Its `ULineTraceComponent` traces from the player view each frame, updates the crosshair through `AHorrorGamePlayerController`, and dispatches an interaction through `IInteractableInterface` when the player presses interact.

Before dispatching, `ULineTraceComponent` checks an actor's `UQuestComponent`: a required-quest interaction is blocked until its required tag is finished. Puzzle actors derive from `APuzzleInteractables`; when activated, that base hides the player, blends the view to the machine, disables player input, and enables input on the machine. `ExitFromInteractable()` restores the player, camera, input, and crosshair.

### Equipment puzzles

![Equipment Puzzle Flow](docs/equipment-puzzles.gif)

Each puzzle uses the shared `APuzzleInteractables` interaction and quest-component path, then implements its own completion rule:

| Actor | Interaction and completion |
| --- | --- |
| `AGeneratorMachine` | Clicking its four configured mesh buttons marks them pressed; once all four have been pressed, it completes its quest and broadcasts a light update through `UWorldSystem`. |
| `AMorseCode` | Generates a code objective, plays its configured Morse signal as timed light and audio cues, lets the player increment three displayed digits, and completes the quest when the digits match. |
| `ASatelite` | Chooses a target valve rotation when its quest starts; rotating the valve to that target completes the quest. |
| `ASignalWave` | Chooses a target knob rotation on interaction; matching it completes the quest. |

`AMorseCodeNumberWidget` presents the entered digits. `AGeneratorMachine` and `AMorseCode` use the configured button-interaction action to deproject the cursor and trace clickable components; the satellite and signal-wave actors bind their respective rotation actions.

### Quest progression and feedback

![Quest Progression](docs/quest-progression.gif)

At startup, `AHorrorGamePlayerController` asks `UQuestSubSystem` to start the `Quest.Test` tag. The subsystem loads `GlobalQuestTable` from `UGameSettings` (`Config/DefaultGame.ini` points to `/Game/Blueprint/Datas/DT_Quest`) and broadcasts `OnQuestStarted` and `OnUpdateQuest`. `UQuestWidget` listens for quest updates and displays the row's name and description.

`UQuestComponent` connects world actors to that sequence: it can gate an interaction on a required tag, submit its completion tag, or asynchronously load a mesh when its configured quest starts. When the active quest is completed, `UQuestSubSystem` validates the tag, records it as finished, broadcasts `OnCheckJumpscare`, and starts the row's `NextQuest`. Puzzle actors also listen to quest-start events for their own setup, such as selecting the satellite target.

### World response, enemy awareness, and scares

![World Response and AI](docs/world-response.gif)

`UWorldSystem` is a world subsystem that exposes light and random-event delegates. `ALightBase` subscribes to light updates and hides its light for a `Generator` random event. `AGeneratorMachine` broadcasts light updates on puzzle completion and when its associated quest starts. `UGameSettings` configures the event choices (`Satellite` and `Generator`) and a five-second delay. `InitiateRandomEvent()` schedules and broadcasts a selected event after that delay, but there is no C++ call site for the method in the checked-in source; Blueprint wiring may invoke it.

The enemy code is separate from the puzzle flow. `AEnemyBase` reads blackboard state and marks the player spotted when the configured gaze check passes. Custom Behavior Tree services and tasks update player location, toggle gaze checks, start a sneak timer, reset a boolean key, and teleport an enemy to a configured hiding location. `AJumpscareTrigger` supports vision, collision, and sound trigger types; it can preload assets on player overlap or in response to `UQuestSubSystem::OnCheckJumpscare`, then play a sequence, sound, or physics-enabled object scare.

## Controls

Gameplay scripts bind these Enhanced Input **action identifiers**. The physical keyboard/mouse keys are assigned in the `.uasset` mapping contexts, not in `Config/DefaultInput.ini` or the C++ bindings. The mapping-context assets are Git LFS files; inspect them in Unreal Editor to confirm or change their key assignments.

| Input action | In-game action | Mapping / implementation |
| --- | --- | --- |
| `IA_Move` | Move the first-person character | `AHorrorGameCharacter::MoveInput` |
| `IA_Look`, `IA_MouseLook` | Look / aim | `AHorrorGameCharacter::LookInput` |
| `IA_Jump` | Jump | `AHorrorGameCharacter::DoJumpStart` / `DoJumpEnd` |
| `IA_Interact` | Trace and interact with the targeted actor | `AHorrorGameCharacter::Interact` |
| `IA_TogglePauseMenu` | Open or close the pause menu | `AHorrorGamePlayerController::TogglePauseMenu` |
| `IA_ExitInteraction` | Leave the focused puzzle interaction | `AHorrorGamePlayerController::UnInteractingMode` |
| `IA_ButtonInteract` | Click puzzle-machine controls | `AGeneratorMachine`, `AMorseCode` |
| `IA_KnobRotation` | Rotate the signal-wave knob | `ASignalWave` |
| `IA_ValveRotation` | Rotate the satellite valve | `ASatelite` |
| `SprintAction` | Sprint and recover stamina | `AHorrorCharacter` in the horror variant |

The action assets live under `Content/Input/Actions/`; mapping contexts include `IMC_Default`, `IMC_MouseLook`, and `IMC_ExitInteraction`. Input properties are assigned by the corresponding Unreal assets. The C++ horror variant also binds a sprint action, but its physical key is asset-configured as well.

## Tech Stack

- **Engine:** Unreal Engine 5.8 (`HorrorGame.uproject`)
- **Languages:** C++ gameplay code; C# Unreal Build Tool module and target rules
- **Engine modules used:** Enhanced Input, UMG/Slate, AIModule, Gameplay Tags, StateTree, GameplayStateTree, Level Sequence, and Movie Scene, alongside core Unreal modules.
- **Plugins enabled in the project:** `ModelingToolsEditorMode` (Editor only), `StateTree`, and `GameplayStateTree`.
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

## Getting Started

1. Install **Git** and **Git LFS**, then clone the repository and fetch its asset files:

   ```bash
   git clone https://github.com/ItsShahhh/SilentRadioTower.git
   cd SilentRadioTower
   git lfs install
   git lfs pull
   ```

2. Install **Unreal Engine 5.8** and the C++ toolchain for your platform. The project includes Windows Visual Studio solution files; on other platforms, use the toolchain supported by your Unreal Engine installation.
3. Open `HorrorGame.uproject` in Unreal Engine. If prompted, allow the `HorrorGame` C++ module to compile; regenerate IDE project files if your platform or engine installation requires it.
4. Run from the Unreal Editor using the configured startup map, `/Game/FirstPerson/Lvl_FirstPerson`.
5. To build/package, use the editor's **Platforms** menu and select your target platform and build/package action. C++ development builds can also be launched from the generated IDE project using the `HorrorGameEditor` target.

> **Asset note:** Unreal `.uasset` and `.umap` files are stored with Git LFS. Without `git lfs pull`, these paths contain pointer text rather than usable editor assets.
