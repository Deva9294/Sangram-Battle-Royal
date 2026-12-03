# SANGRAM — Free asset acquisition and Unreal integration plan

Status: sourcing shortlist and integration contract. No external binary assets have been downloaded or imported by this document.

## Locked project decisions
- Engine: Unreal Engine 5.6
- Budget: free assets only; do not add paid marketplace dependencies
- First map: original Central India-inspired region
- First playable target: offline third-person slice on Android
- Art direction: grounded realistic Indian rural setting; do not copy PUBG/Free Fire assets, map layouts, UI, audio or branding
- Target hardware: low-end Android first; preserve detailed source assets but use mobile LODs and scalable rendering. Do not force native 4K rendering.

## Candidate asset shortlist — verify before claiming/importing

| Need | Candidate source | Intended use | Gate before import |
|---|---|---|---|
| Soldier / humanoid base | Fab free Unreal 3D listings: https://www.fab.com/channels/unreal-engine?is_free=1 | Find a realistic rigged humanoid or survival character | Confirm currently free, UE 5.6 compatibility, skeletal rig, commercial-use licence, texture sizes and redistribution terms |
| Locomotion / combat animation | Fab free animation listings: https://www.fab.com/channels/unreal-engine?is_free=1&listing_types=animation | Idle, walk, run, crouch, aim, fire, reload, hit and death | Prefer one consistent skeleton; verify clip list, root motion, retargeting rights and UE version |
| Parachute / skydiving | Fab animation listing search; candidate title: “Free Animation Set - Zipline - Skydiving - Glide - Paraglider - Dash - Falling” | Later parachute entry prototype | Confirm free status, clip availability, licence and skeleton compatibility |
| Environment meshes | Fab free 3D listings: https://www.fab.com/channels/unreal-engine?is_free=1&listing_types=3d-model | Buildings, trees, rocks, props, weapons | Prefer realistic PBR assets; check listing licence, UE version, collision and mobile complexity |
| PBR surfaces | Poly Haven: https://polyhaven.com/ | Soil, plaster, brick, concrete, gravel, metal, wood | CC0 source; record exact asset page and resolution; create mobile texture variants |
| HDRI / sky reference | Poly Haven: https://polyhaven.com/ | Lighting and sky reference for desktop preview | CC0; do not use expensive desktop lighting setup as Android runtime default |
| Additional PBR library | ambientCG: https://ambientcg.com/ | Road, dirt, wall and ground materials | Verify asset page licence and use optimized texture sizes |
| Character / prop backup | Kenney: https://kenney.nl/assets | UI icons and simple prototype props only | CC0; use only where visual style does not undermine realistic art direction |

Fab free listings and limited-time free drops can change. Check the exact product page at acquisition time and retain a screenshot or licence record. A search-result title is not proof that a particular asset is still free or compatible.

## First acquisition batch
1. One rigged soldier mesh with neutral/base pose and a documented skeleton.
2. One matching animation pack covering idle, walk, jog, sprint, crouch, jump/land, aim, fire, reload, hit and death. If one pack cannot cover all clips, select only packs that can be retargeted cleanly.
3. One modular rural building kit, one regional vegetation/rock set, and a small prop set (crates, sacks, barriers, poles, hand pump).
4. PBR materials for dusty soil, dry grass, plaster, exposed brick, corrugated metal, concrete and asphalt.
5. One weapon mesh set only after its licence and animation compatibility are verified.

## Central India first map assembly order
Build the first 600 m × 600 m playable slice before expanding toward the planned 1.2 km × 1.2 km region:
1. Kesla Bazaar blockout: market lane, tea stall, repair shop, bus stop and overhead cables.
2. Adjoining fields: dry crop rows, dirt tracks, irrigation ditch and pump house.
3. Kheriya Hamlet edge: courtyard homes, boundary walls, hand pump and cattle shed.
4. Quarry vista as a distant landmark, not a fully traversable POI in the first slice.
5. Add collision, navmesh, spawn points, loot anchors and three test sightlines (close, medium, long).

## Unreal import and integration gates
- Import into dedicated /Game/SANGRAM/Characters, /Animations, /Environment, /Weapons, /Materials and /Audio folders.
- Keep source archive and original licence URL outside cooked runtime content.
- Retarget animations through IK Rig / IK Retargeter only after confirming bone mapping and scale.
- Create a soldier Character Blueprint that assigns the imported mesh, Animation Blueprint, capsule dimensions and camera offsets.
- Add weapon mesh + socket + montage only after reload/fire clips are verified.
- Build the first map as a real .umap; add collision, navigation bounds, lighting and Android scalability profile.
- Use LODs, texture streaming, conservative foliage density, limited dynamic shadows and mobile-scaled resolution. Keep Nanite/Lumen out of the Android baseline unless a real device profile proves acceptable.
- Run Unreal Editor compile, standalone PIE test, Android cook/package, install and on-device QA before calling any milestone complete.

## Asset register requirements
For every asset actually acquired, update ASSET_SOURCES.md with:
- Exact product/asset name and creator
- Direct product/source URL
- Date acquired and displayed price/free status
- Exact licence name and link
- UE version / file format / skeleton
- Modifications and import settings
- Whether redistribution inside a packaged game is permitted

## Build environment limitation
The repository's current GitHub Actions Android workflow is a Unity workflow, not an Unreal build. A valid Unreal Android APK requires Unreal Engine 5.6 installed with the Android SDK/NDK/JDK toolchain and enough build resources. Do not point the existing Unity workflow at this project or report a successful APK until an Unreal build runner has actually compiled, cooked, packaged and produced the APK.

## Acceptance criteria for the first playable slice
- A real rigged soldier mesh is visible at correct human scale.
- Idle / locomotion / jump / aim / fire / reload / death animations play without bind-pose fallback.
- Touch joystick, camera drag, aim, fire, reload and jump controls work on Android.
- Kesla Bazaar + adjoining field is a real playable Unreal level, not a written map plan or procedural placeholder.
- At least 5 offline bots can navigate and engage the player; no online multiplayer claim in this milestone.
- Loot pickup, health, shrinking safe zone and last-survivor result work in one offline match.
- APK installs and runs on a physical Android device with stable memory and thermal behavior.
