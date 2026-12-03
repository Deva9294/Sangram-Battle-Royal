# SANGRAM mobile controls and Android build checklist

This guide records the Unreal C++ control surface and editor steps. It does not claim that a touch HUD or APK already exists.

## Current character control surface

```text
Move:       MobileMoveForward(float) / MobileMoveRight(float)
Look:       MobileLook(FVector2D)
Fire:       MobileFire()
Reload:     MobileReload()
Jump:       MobileJump()
Sprint:     MobileSprint(bool)
Crouch:     MobileCrouch(bool)
Aim / ADS:  MobileAim(bool)
```

Keyboard/gamepad prototype mappings: WASD/left stick movement, mouse/right stick look, Space jump, Shift sprint, Ctrl/face-right crouch, right mouse/left trigger aim, left mouse/right trigger fire, R/face-left reload.

Aim currently narrows the third-person camera distance and FOV. It is not a finished weapon-sight ADS system.

## Greybox map and offline gameplay test

ASangramVillageBlockout creates a collision-enabled Kesla Bazaar greybox using Unreal primitive cube meshes. It includes a road, market shop shells, hamlet edge, farm shed, godown and low cover. It is a gameplay layout blockout only; replace it with licensed environment art for the realistic visual target.

In a new Unreal level:
1. Place ASangramVillageBlockout at world origin.
2. Place a PlayerStart on the main road.
3. Add a Nav Mesh Bounds Volume covering the whole blockout; press P and ensure intended bot routes are green.
4. Place bot characters using ASangramCharacter; set AI Controller Class to ASangramBotController and Auto Possess AI to Placed in World or Spawned.
5. Place ASangramSafeZone and set its initial radius, minimum radius, shrink duration and outside damage.
6. Place ASangramLootPickup actors. Set LootType to Health or Ammo and set Amount. Health pickups are consumed only when the player is below max health; ammo pickups add reserve ammo up to the weapon's configured cap.
7. Set the level GameMode to ASangramGameMode and test in Play-in-Editor. Start the match through the GameMode's StartBattle callable after at least two health-component pawns are registered.

## Mobile UMG HUD still needs editor assets

The actual touch HUD Widget Blueprint is not yet in the repository. Create WBP_SangramTouchHUD:
- Left virtual joystick -> MobileMoveForward / MobileMoveRight.
- Right drag area -> MobileLook.
- Hold buttons -> MobileAim, MobileSprint, MobileCrouch.
- Tap buttons -> MobileFire, MobileJump, MobileReload.
- Bind ammo and health display to the OnAmmoChanged and OnHealthChanged component delegates.

Create the widget in the owning Player Controller and add it to viewport on Android. Test on a real touchscreen at common phone aspect ratios; editor mouse clicks do not count as mobile QA.

## Android packaging checklist (Unreal 5.6)

Prerequisites:
- Unreal Engine 5.6 installed on a Windows or Linux build machine.
- Matching Android SDK, NDK and JDK configured in Unreal.
- Android platform support installed and SDK licences accepted.
- Release signing keystore for release builds; debug package for first device tests.

Steps:
1. Open Unreal/SANGRAM.uproject and compile C++.
2. Fix every compile/runtime error before packaging.
3. Validate Android SDK settings and ARM64 target.
4. Set the test level and GameMode; ensure PlayerStart, navigation, bot, safe zone and pickups are placed.
5. Import the rigged soldier and animations; assign mesh and Animation Blueprint in a Character Blueprint derived from ASangramCharacter.
6. Create and wire the UMG touch HUD.
7. Package Android, install the APK and test a short offline match.
8. Record APK size, launch, sustained frame rate, memory, heat and battery drain.

## Android quality policy

Preserve detailed high-resolution source assets, but do not force 4K internal rendering on phones. Start with a 30 FPS low tier and balanced tier with dynamic resolution, LODs, texture streaming and conservative shadows. Increase quality only after sustained real-device profiling.

## First APK exit criteria

- Unreal Editor compile succeeds.
- Test level loads; player movement, aim, fire, reload, crouch and jump work.
- Bots navigate and damage the player.
- Health/ammo pickups work.
- Safe-zone shrink and outside damage work.
- Touch HUD works on an Android touchscreen.
- ARM64 APK installs, launches and completes an offline match without crashing.
