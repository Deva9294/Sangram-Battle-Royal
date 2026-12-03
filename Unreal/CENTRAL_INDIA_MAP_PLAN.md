# SANGRAM — Central India map production plan

## Identity and art direction

An original fictional battle-royale region inspired by the landscape and settlement patterns of central Madhya Pradesh. The map must not reproduce a real village, protected site, or another game's recognizable layout. The visual target is grounded realism: weathered plaster, exposed brick, corrugated metal, dusty asphalt, dry grass, teak/sal forest edges, monsoon drainage, power lines, hand-painted shop signs and believable Indian street clutter.

## First vertical-slice footprint

- Playable footprint: approximately 1.2 km × 1.2 km; start with a 600 m × 600 m art/lighting slice.
- Terrain: gently rolling plateau, seasonal nullah, two low rocky ridges and a dry agricultural basin.
- Traversal: one two-lane state road, village lanes, dirt farm tracks and footpaths.
- Combat readability: clear silhouettes and cover spacing; avoid dense foliage blocking every sightline.
- Android target: scalable LODs, HLODs, baked/static lighting where practical, limited dynamic shadow casters, texture streaming and device-scaled resolution.

## Original points of interest

| POI | Visual identity | Gameplay purpose |
|---|---|---|
| Kesla Bazaar | compact market street, tea stall, repair shop, bus stop, overhead cables | close-range urban combat and loot |
| Narmada Agro Yard | grain godown, tractor shed, weighbridge, stacked sacks | medium-range cover and verticality |
| Satpura Checkpost | small road checkpoint, barriers, watch shelter | road ambush and rotations |
| Kheriya Hamlet | courtyard homes, brick walls, cattle sheds, hand pumps | close-quarters village combat |
| Old Stone Quarry | stepped rock face, crusher shed, gravel piles | long sightlines and elevation |
| Canal Farms | irrigation channel, pump house, crop rows, field paths | low-cover rotations |
| Forest Rest House | isolated government-style rest house at teak-tree edge | high-risk landmark and landmark navigation |

## First playable slice

Build only Kesla Bazaar plus its adjoining fields first. It should include:
1. One continuous terrain landscape with collision and navigation bounds.
2. 8–12 modular building shells with interiors on selected buildings.
3. One main road, two side lanes, drainage and pedestrian paths.
4. Reusable cover kit: boundary walls, crates, sacks, concrete barriers and parked vehicles.
5. A clear spawn/test area, navmesh, lighting, sky and audio ambience.
6. A combat test route with short, medium and long engagement distances.

## Asset and material requirements

- Soldier: human-proportioned, rigged skeletal mesh; neutral/base pose; UE mannequin-compatible skeleton preferred, otherwise documented IK retargeter.
- Required animation set: idle, walk, jog, sprint, start/stop, crouch idle/move, jump/fall/land, aim idle/move, fire, reload, hit reaction and death.
- Environment: modular PBR building kit, road/soil/concrete materials, regional vegetation, utility poles/wires, Indian street props and vehicle props.
- Record creator, source URL, license, modifications and import settings in `ASSET_SOURCES.md` before committing any external asset.
- Do not use ripped game assets, unlicensed scans, or assets with unclear redistribution rights.

## Unreal assembly checklist

1. Create a Landscape and import a heightmap or sculpt the first 600 m slice.
2. Set World Partition only if the final world size justifies it; keep the first slice simple.
3. Import modular meshes with Nanite disabled for mobile-target assets unless a device test proves it viable.
4. Configure LODs, collision, lightmap UVs, material instances and texture groups.
5. Place POI modules and cover; build navigation.
6. Set a consistent exposure range and a warm, dusty late-afternoon lighting pass; validate readability at phone brightness.
7. Profile on target Android hardware before increasing foliage, shadows or texture sizes.

## Honest delivery gate

This document is a production specification, not a finished map. No environment meshes, soldier model, animation clips, Unreal level asset, or APK are included yet. The level becomes a real deliverable only after assets are imported, assembled in Unreal Editor, compiled/cooked, and checked on a device.
