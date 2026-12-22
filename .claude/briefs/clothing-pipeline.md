# Clothing pipeline brief (written 2026-12-12 from the SkovmarkWeaponsPack work)

Source: what was learned making SKV_Boots_01, SKV_Pants_01, SKV_Jacket_01 and SKV_SmokeTop_01 in SkovmarkWeaponsPack
(Nov 30, 2026). On 2026-12-12 they were MOVED here (same paths and GUIDs). This pack is a standalone clothing mod.

## Goal

New Skovmark uniforms, footwear and gear made and registered in this addon, worn correctly in game (facing, no skin poking
through in real poses), with a ground item and prefab each.

## Facts (from the weapons pack work, confirmed in game unless marked)

- Paths: `Assets/Characters/Footwear/SKV_<Name>_01/`, `Assets/Characters/Uniforms/SKV_<Name>_01/`, prefabs in
  `Prefabs/Characters/Footwear` and `Prefabs/Characters/Uniforms`. Each item: `<name>.fbx` (worn) + `<name>_item.fbx` (folded
  ground item), `Data/<name>.emat`, `_BCR` and `_NMO` textures. Always use the `SKV_` prefix: same path + name as another addon
  gives identical GUIDs.
- Rigging: skeleton from `Vest_SampleVest_01.fbx`, skin weights from `Character_Template.fbx` (Bohemia "Sample Mod - New
  Character", APL: credit in CREDITS.txt, do not copy its assets). Blend weights across overlapping layers.
  Import with ExportSkinning + ExportSceneHierarchy.
- FACING RULE: the sample vest skeleton faces +Y in Blender; Character_Template and the user's clothes face -Y. Rotate the
  fitted mesh (and weight-source body) 180 deg about Z before binding; check left verts sit at Left bones. Verify in the
  imported `.txo` that mesh and LeftFoot etc. share the same x/z sign, else gear is worn backwards.
- Prefab: "Duplicate to addon" a base-game item (keeps OverrideMeshesToHide), then swap models. Uniforms were duplicated from
  Jacket/Pants_US_BDU_base; removed the US faction tag and DeflatedModel.
- Poke-through: collar takes the neck skin's own weights (points within 2-7 cm of Head_Template's neck incl. Head/Neck3).
  Add Arm_L/Arm_R to OverrideMeshesToHide under long sleeves. Pushing sleeves outward made it worse.
  Test in REAL poses (`p_rfl_sampleweapon_01_offset.txa` aim pose; `pne_`/`cro_` insp files for prone/crouch).
- Single-sided cloth: "Cull none" in the .emat shows insides. Matte boots: BCR alpha roughness remap .5+.5r.
- Model sources: `Desktop\Arma Reforger\Models\SKV Clothing\` (v2 garments, backups `addon_backup_before_v6/v7`),
  `Desktop\Old uniform`, `Desktop\SmokeTop`. Blender: `F:\SteamLibrary\steamapps\common\Blender\blender.exe`.
  Game paks: `C:\Program Files (x86)\Steam\steamapps\common\Arma Reforger\addons\data`.

- Soldier gear (2026-12-12, not yet tested in game): one vest slot only, so the Belts are the vest
  (`Prefabs/Characters/Vests/SKV_Webbing/`) and pouches/canteen/bayonet/buttpack/medic case are skinned parts in its named
  slots (no pivot). Loadout variants are prefabs (Rifleman, RiflePouches, MG, SMG, Medic). Script: scratchpad `rigall.py`;
  source is always `Soldier gear\<item>\backup_before_rig\`, never the addon FBX (that is the output).
- Headgear materials must hide in first person like base-game ones: inherit
  `{5CDDE2709BA9A5EE}Assets/_BaseMaterials/Characters_MatPBRBasic.emat`, `AllowUserAlphaBias 1`,
  `DisableUserAphaInShadow 1`, `OpacityMap "{70A53F4EA373F142}Assets/Characters/Basebody/Data/HeadClipping_A.edds"`.
  Without it the brim covers the first-person view.
- Helmet collider gamemat: `{A40222E16991AB27}...manganese_steel_1.12mm.gamemat`. The sample's hard_aramid_10mm is gone.

## Steps for the worker (per item)

1. Work on a copy of the source .blend/.fbx. Fit, rotate per the facing rule, transfer skeleton and weights.
2. Export worn + item FBX into the asset folder. Close any open world in World Editor first (an import once crashed Workbench
   and lost world changes); import one file at a time. Let Workbench create GUIDs and .meta files.
3. Duplicate a matching base-game item to this addon, swap models, set OverrideMeshesToHide.
4. Check facing in the `.txo`, then ask the user to test in game. Record what was confirmed.

## Do not touch

`resourceDatabase.rdb`, `addon.gproj`, `.meta` files and GUIDs by hand; original source models; SkovmarkWeaponsPack (it no longer holds clothing; do not add any there).

## Missing or open

- The moved items have not yet been opened in Workbench from this pack. Backup of the pre-move state:
  `Desktop\Arma Reforger\Models\SKV Clothing\backup_before_move_to_clothingpack`.
- v6/v7 neck/sleeve fixes were imported but not confirmed in game.
