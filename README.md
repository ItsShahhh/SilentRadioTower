# Silent Radio Tower

[![Unreal Engine](https://img.shields.io/badge/Unreal%20Engine-5.8-313131?logo=unrealengine)](https://www.unrealengine.com/)
[![C++](https://img.shields.io/badge/C%2B%2B-gameplay-00599C?logo=cplusplus)](https://isocpp.org/)
[![C#](https://img.shields.io/badge/C%23-build%20rules-68217A?logo=csharp)](https://learn.microsoft.com/dotnet/csharp/)

![Gameplay Preview](docs/gameplay-preview.gif)

![Core Mechanic Demo](docs/mechanic-showcase.gif)

A first-person horror project built around tuning strange signal equipment. Explore, solve hands-on machine puzzles, and follow a quest chain while enemy awareness and tag-triggered scares add pressure.

---

## About the Game

The project combines a first-person character with equipment-focused interactions: a generator four-button puzzle, a randomized Morse-light/code puzzle, a satellite valve alignment, and a signal-wave tuning knob. Completing interactions advances a data-table quest chain; the code also includes enemy awareness and several types of jumpscare trigger.

The implemented objective is progression through the quest rows configured in `DT_Quest`. The repository does not define a hard-coded ending or a separate “restore the tower” win state.

---

## Player Mechanics

### First-Person Interaction

![First-Person Interaction](docs/interaction-flow.gif)

**Overview:** Aim at an actor to reveal the crosshair state and interact with supported world objects. Puzzle interactions focus the camera on the machine and temporarily transfer input from the player to that actor.

**Technical Implementation:**
- `AHorrorGameCharacter` binds Enhanced Input actions for movement, looking, jumping, and interaction.
- `ULineTraceComponent` traces from the player view each frame, updates the crosshair through `AHorrorGamePlayerController`, and dispatches interactions through `IInteractableInterface`.
- Before dispatching, `ULineTraceComponent` checks an actor's `UQuestComponent`. Required-quest interactions are allowed only after the required quest tag is finished.
- Puzzle actors derive from `APuzzleInteractables`. Its interaction implementation hides the player, blends the view to the machine, disables player input, and enables input on the machine. `ExitFromInteractable()` restores the player, camera, input, and crosshair.

### Generator and Lighting

![Generator Puzzle](docs/generator-puzzle.gif)

**Overview:** Complete the generator interaction by pressing all four of its configured buttons. Its completion and quest state are connected to the world's light-update system.

**Technical Implementation:**
- `AGeneratorMachine` records presses on its four button mesh components and ignores a button that has already been pressed during the current attempt.
- When all four have been pressed, it resets the button flags, broadcasts `OnUpdateLight(true)` through `UWorldSystem`, completes its `UQuestComponent` quest, and exits the focused interaction.
- When the matching quest starts, `AGeneratorMachine` broadcasts `OnUpdateLight(false)`.
- `ALightBase` subscribes to `UWorldSystem::OnUpdateLight` and updates its light visibility.

### Morse Code Puzzle

![Morse Code Puzzle](docs/morse-code-puzzle.gif)

**Overview:** Read timed Morse signals from the machine's light and audio cues, enter the three-digit objective using its controls, and confirm the code.

**Technical Implementation:**
- `AMorseCode` randomizes its code objective at `BeginPlay` and obtains its display from the `UMorseCodeNumberWidget` attached to its widget component.
- Activating the light button plays the configured audio cue and steps through the configured dot/dash signal sequence, showing the light for the corresponding short or long beep duration.
- The three digit buttons cycle their displayed values from 0 to 9. The confirm button compares those values with the objective.
- A correct code calls `UQuestComponent::CompletedQuest()` and exits the focused interaction.

### Satellite Valve and Signal Tuning

![Signal Equipment](docs/signal-equipment.gif)

**Overview:** Adjust a satellite valve or signal-wave knob until it reaches its current target rotation.

**Technical Implementation:**
- `ASatelite` binds its configured valve-rotation input while interacted with. On the matching quest-start event, it chooses a target rotation; reaching that target completes its quest.
- `ASignalWave` chooses a target knob rotation when interacted with and binds its knob-rotation input. The knob is clamped to its supported range, and matching the target completes its quest.
- Both actors share the `APuzzleInteractables` focus-and-exit flow and use `UQuestComponent` to report completion.

### Enemy Awareness and Jumpscares

![Enemy and Jumpscare Mechanics](docs/enemy-and-jumpscare.gif)

**Overview:** The project includes blackboard-driven enemy awareness and vision-, collision-, and sound-triggered scare actors.

**Technical Implementation:**
- `AEnemyBase` reads blackboard state and marks the player spotted when its gaze check is enabled and the player's forward direction meets the configured threshold.
- Custom Behavior Tree services and tasks update player location, enable or disable gaze checks, start a sneak timer, reset a boolean key, and teleport an enemy to a configured hiding location.
- `AJumpscareTrigger` supports vision, collision, and sound trigger types. It asynchronously loads configured assets, then can play a Level Sequence, sound, or physics-enabled object scare.
- A jumpscare can preload from a player overlap or subscribe to `UQuestSubSystem::OnCheckJumpscare` and preload when its configured quest tag is reported.

---

## Game Systems

### Quest Progression

![Quest System](docs/quest-progression.gif)

**Overview:** A data-table quest chain coordinates puzzle requirements, quest descriptions, completion, and quest-triggered callbacks.

**Technical Implementation:**
- At startup, `AHorrorGamePlayerController` asks `UQuestSubSystem` to start the `Quest.Test` tag.
- `UQuestSubSystem` loads `GlobalQuestTable` from `UGameSettings`. `Config/DefaultGame.ini` points this setting to `/Game/Blueprint/Datas/DT_Quest`.
- The subsystem broadcasts `OnQuestStarted` and `OnUpdateQuest`; `UQuestWidget` listens for quest updates and displays the row's name and description.
- `UQuestComponent` can gate interaction on a required tag, submit its completion tag, or asynchronously load a mesh when its configured quest starts.
- On completion of the active quest, `UQuestSubSystem` validates the tag, records it as finished, broadcasts `OnCheckJumpscare`, and starts the row's `NextQuest`.

### Random Events

![World Event](docs/world-event.gif)

**Overview:** `UWorldSystem` exposes delegates for world-light updates and configured random events. The game settings list `Satellite` and `Generator` as event types.

**Technical Implementation:**
- `UGameSettings` configures the event map and a five-second delay.
- `UWorldSystem::InitiateRandomEvent()` schedules a one-shot timer and broadcasts the selected event through `OnUpdateRandomEvent`; `ALightBase` listens for this event and hides its light for a `Generator` event.
- `AGeneratorMachine` also sends light updates through `OnUpdateLight`.
- There is no C++ call site for `InitiateRandomEvent()` in the checked-in source; Blueprint wiring may invoke it.

---

## Controls

Gameplay scripts bind these Enhanced Input **action identifiers**. Physical keyboard and mouse keys are configured in the `.uasset` mapping contexts, not in `Config/DefaultInput.ini` or the C++ bindings. These assets are stored with Git LFS; open them in Unreal Editor to confirm or change their key assignments.

| Input action | In-game action | Implementation |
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

Action assets live under `Content/Input/Actions/`; mapping contexts include `IMC_Default`, `IMC_MouseLook`, and `IMC_ExitInteraction`. Input properties are assigned by the corresponding Unreal assets. The C++ horror variant also binds a sprint action, but its physical key is asset-configured as well.

---

## Tech Stack

- **Engine:** Unreal Engine 5.8 (`HorrorGame.uproject`)
- **Languages:** C++ gameplay code; C# Unreal Build Tool module and target rules
- **Engine modules:** Enhanced Input, UMG/Slate, AIModule, Gameplay Tags, StateTree, GameplayStateTree, Level Sequence, and Movie Scene, alongside core Unreal modules.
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

---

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
