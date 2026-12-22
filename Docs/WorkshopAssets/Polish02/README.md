# Lazarus workshop 02  /  W.1–W.4

**24 new exhibits awaiting art review**  ·  21 December 2026  ·  SurvivorDemo

Use [Review.html](Review.html) to compare both GLBs in matched Blender studio views. Drag the divider, then choose **Unreal** for the saved gallery exhibit. **Detail** focuses on one part of the asset. The clay, UV grid and reduced meshes are Unreal captures with temporary overrides. Use the arrow keys to move between stations. The [index](Index.jpg) follows the gallery rows.

Open `/Game/Survivor/WorkshopAssets/Maps/Lvl_Wrokshop_Assets` and head straight through A–D. E begins just past the diagnostic pots. On each row 01–03 are on the left as you approach, 04–06 on the right. Record the station and view with any feedback. The [inventory](Inventory.csv) links the names, packages, pivots, dimensions, sources and provenance. [Checks.json](Checks.json) holds the measurements and [PIE.jpg](PIE.jpg) shows the player approaching row E.

| Row | Inspect first | What to look for |
| --- | --- | --- |
| E · Transit | [Timetable](Views/E02_Detail.jpg), [cart](Views/E04_Detail.jpg), [awning](Views/E06_Detail.jpg) | Check text wear, thin wire at a distance and the torn hem. The canopy pivot sits 3.1 m above the gallery floor. |
| F · Quayside | [Pallet](Views/F02_Detail.jpg), [railing](Views/F04_Detail.jpg), [harbour light](Views/F05_Detail.jpg) | Inspect the broken slat, bent bars and hood. The lamp is unlit. F06 uses a separate 12 cm display post to show how the bindweed wraps a support. |
| G · Verge | [Alder grid](Views/G01_UV_Check.jpg), [spruce](Views/G05_Detail.jpg), [bank roots](Views/G06_Detail.jpg) | Review bark scale near forks and root transitions. The bank hides the buried sections of the root assembly. |
| H · Reclaim | [Dandelion](Views/H02_Detail.jpg), [hedge](Views/H03_LOD2.jpg), [ivy](Views/H06_Detail.jpg) | Check leaf cutouts, density, edge shimmer and reduced detail. H04 spans two supports spaced 2.4 m apart. |

## W.1 · Geometry

Reopened the editable scenes, adjusted selected plant silhouettes and hard edges, and rebuilt the exchange meshes. All 24 packed Blender copies and GLB reimports passed triangle, UV and vertex color checks. All 159,198 full-detail triangles are accounted for. Source topology checks found zero degenerate or duplicate triangles, nonmanifold edges, winding conflicts, opposed normals or flagged tangents. Open foliage and canvas borders are intentional. Local checks cannot rule out every self-intersection or contact between assembled parts.

## W.2 · UVs

Preserved printed graphics and refit stretched charts within their existing atlas bounds. No UVs outside the atlas or collapsed UV triangles were detected. The metric is the area-weighted percentage of surface above an 8∶1 local stretch ratio, rounded to two decimals. The largest changes were F06 from 13.72% to 0.00%, F05 from 9.28% to 0.00% and G01 from 12.11% to 3.80%. G01 is the largest remainder. F01 retains 2.02%. Shared UV space is intentional. Check these surfaces again in the target environment if the camera approaches closely.

## W.3 · Surfaces

Added three editable layers to each asset with separate treatments for foliage, timber, hardware and fabric. Updated roughness and normal detail and added vertex contact shade and pigment variation. Verified 24 layered Krita documents with 356 paint layers and 72 PNGs. Base color is sRGB. ORM is linear occlusion, roughness and metallic. Unreal flips the green channel on NormalGL. The spruce, dandelions, hedge and ivy use two-sided masked materials with a 0.45 cutoff and alpha coverage scaling. Alpha was compared pixel for pixel to the original and embedded GLB textures. The awning uses an opaque two-sided material.

## W.4 · Unreal

The gallery now holds 47 exhibits. Original station transforms and mesh paths were compared after reload. New packages are under `/Game/Survivor/WorkshopAssets/Polish02`. The new masters use the existing diagnostic grids. Each new asset has a dedicated material instance, three texture maps and three mesh detail levels. Totals across one of each are 159,198 / 112,262 / 71,875 triangles. Saved settings include imported normals, full precision UVs, vertex colors and automatic lightmap generation. One authored UV channel is reported per source mesh. A separately baked lightmap was not validated.

- **Map Check** returned 0 errors and 0 warnings after save and reload.
- **Collision** matched 14 blocking props and 10 nonblocking plant exhibits. Simple and complex rays and a 30 cm capsule sweep were sampled per exhibit with other static meshes ignored. Both rays passed through the seven sampled gaps at E01, E04, E05, E06, F02, F04 and F05. Simple shapes approximate the substantial parts. They omit fine cables, twigs and some overhangs.
- **PIE** with BP_InteriorSurvivor_C reached all 20 targets over 279.2 m in 169.7 seconds of game time, covering the center aisle, both ends of each new row and the return to spawn. Pawn center height stayed at 88.15 cm. The route used movement input without teleporting or changing speed.

The first transit captures showed low-resolution text. Close-range captures after streaming show the print clearly. Verify streaming under gameplay load, transitions between detail levels, thin wires and cutout aliasing at the intended camera distance. No packaged build, gameplay interaction, performance benchmark or environment-specific physics test was run.

## Preservation

The map had existing uncommitted work. The pre-review map and hashes are stored outside Content at `D:/Unreal Engine/GitHub/SurvivorDemo-AssetWorkshop/Polish_W1-W4_02/Build/Baseline`. Only the map changed among the 679 pre-existing files fingerprinted. The original batches, prior review documents and approved packages remain in place. The live editable variants are in the parent source set beside Build. Keep that directory for future reimports. This group has not been promoted to PassedInitialReview.

