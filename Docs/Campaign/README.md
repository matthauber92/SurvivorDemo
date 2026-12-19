# Lazarus campaign record

Open [the current tracker](index.html) in a browser with JavaScript enabled. No server or Unreal session is needed. The dashboard reads Progress.js on disk. Viewing and filtering it does not save changes or launch jobs.

## Current review

[Phase 16 results](Phase-16/index.html) · [Phase 16 tracker](index.html#regional) · [Change log](Phase-16/Change-log.md)

## Phase 15

[Performance dashboard](Performance/index.html) · [Repeatable test method](Performance/Method.md)

[Phase 15 review](Archive/2026-12-18-Phase-15/Review.html) · [Phase 15 tracker](index.html#district) · [Pass notes](Surfaces/Change-log.md) · [Starting checkpoint](../../Saved/island-graybox/Checkpoints/Lvl_GrayBox-Phase14-2026-12-18.zip)

## Phase 14 review

[Team review](Archive/2026-12-18-Phase-14/Review.html) · [Lighthouse comparisons](Surfaces/Beacon.html) · [Trail study](Surfaces/Fieldwork.html)

[Approved rocky approach](Concepts/Lazarus-Crash-Site-v4-Rocky-Approach.png) · [Phase 14 terrain and lighthouse plan](Surfaces/Rocky-Approach.md)

[Phase 14 tracker](index.html#nature) · [Pass log](Surfaces/Change-log.md)

## Earlier aircraft review

[Phase 13.5G twin-prop wreck](Archive/2026-12-18-Phase-13.5G/Review.html) · [Phase 13.5G checkpoint](../../Saved/island-graybox/Checkpoints/Lvl_GrayBox-Phase13.5G-2026-12-18.zip)

## Before the aircraft change

[Phase 13.5 camera, visibility and horizon](Archive/2026-12-18-Phase-13.5F/Review.html) · [Pass log](Surfaces/Change-log.md) · [Phase 13.5 checkpoint](../../Saved/island-graybox/Checkpoints/Lvl_GrayBox-Phase13.5-2026-12-18.zip)

## Earlier ground and water review

At the end of Phase 13 the team paused for review. See the [Blackpine camera comparison and walkthrough checklist](Blackpine-Camera/index.html). Open [the water review](Archive/2026-12-18-Phase-13E/Review.html) for coastal and inland comparisons and [the ground review](Archive/2026-12-18-Phase-12E/Review.html) for roads, mountains and woodland. The [pass log](Surfaces/Change-log.md) links to the detailed evidence for both phases.

The saved level is `/Game/IslandGraybox/Maps/Lvl_GrayBox`. The [ground checkpoint](../../Saved/island-graybox/Checkpoints/Lvl_GrayBox-Phase12-2026-12-18.zip) and [water checkpoint](../../Saved/island-graybox/Checkpoints/Lvl_GrayBox-Phase13-2026-12-18.zip) preserve the map with its external actors and owned dependencies. Keep the review evidence and checkpoints backed up alongside the project.

## Earlier Phase 11 review

Phase 11.A through 11.J are verified. Work paused on 2026-12-18 for team review after 11.J. Open the [terrain comparisons](Archive/2026-12-18-Phase-11J/Review.html), [interactive field map and walks](Archive/2026-12-18-Phase-11J/Field.html), [change log](Phase-11/Change-log.md) and [added packages](Archive/2026-12-18-Phase-11J/Added-packages.csv). The saved level is `/Game/IslandGraybox/Maps/Lvl_GrayBox`. It still uses the Phase 10 camera and player setup. Review the very tight uphill camera clearance, the station road drop and the long frames seen during captures before wider playtesting.

The [Phase 10 checkpoint](../../Saved/island-graybox/Checkpoints/Lvl_GrayBox-Phase10-2026-12-17.zip) includes all 476 earlier packages. Keep the map, external actors and dependencies together. Preserve both the campaign archive and the detailed evidence under Saved/island-graybox/Review.

## Earlier Phase 10 review

Phase 10 ended on 17 December 2026 with the guided forest in place. Stop here for team review before Phase 11. Open the [illustrated review](Archive/2026-12-17-Phase-10J/Review.html), [interactive track map](Archive/2026-12-17-Phase-10J/Routes.html), [chronological log](Phase-10/Change-log.md) or [camera comparison](Phase-10/Camera/index.html). The [southwest pilot](Archive/2026-12-17-Phase-10D/Southwest-Review.html) preserves the earlier scope.

The level is /Game/IslandGraybox/Maps/Lvl_GrayBox. Phase 10 added 26 removable groups and left the 442-package Phase 08.12 exterior intact. Keep the level, checkpoint and external packages backed up together. [Added-packages.csv](Archive/2026-12-17-Phase-10J/Added-packages.csv) lists the 34 additions including the pilot. Do not treat the review folder as a map backup.

## Planning baseline

The team approved Phase 09 planning on 16 December 2026. The map dots indicate potential sites. Recorded walks verify sampled routes only.

[First review snapshot](Archive/2026-12-16-Phase-09/index.html)  
[Campaign atlas](Archive/2026-12-16-Phase-09/Planning/Phase-09-Campaign-Map.html)  
[Original proposed campaign](Archive/2026-12-16-Phase-09/References/Extraction%20Shooter%20-%20Revised%20Campaign%20and%20Endgame.docx)

The dated set includes the approved map, route tables, site studies, a copy of the draft and two earlier concept studies. Use the atlas for current geography when a concept differs. The survey reports omit links to earlier working files. The Phase 01–08 project history links use the local Saved/island-graybox directory. Bulk captures, scripts and rollback ZIPs stay there. Retain those separately for a full editor restore. The archive contains checksums, not the Unreal packages.

## Maintain the record

1. After each reviewed pass, update the live Progress.js, using the existing rows as examples. Keep stable IDs. Use Proposed, In progress, Blocked, Complete, Verified or Approved as appropriate. Record the result in the evidence field and keep any untested connection explicit. Update date, state, summary, next, phase status and the relevant site or act. Use Verified only for the actual check completed. Reserve Approved for team decisions.
2. Add a dated entry to history at a review stop, including the decision, remaining risks and the archive folder name. Keep earlier decisions. Record changes of direction in a new entry. Track campaign assumptions separately from map changes. Never mark an act playable based on a location study alone.
3. At each milestone create a new Archive/YYYY-MM-DD-Phase-NN folder, using a revision suffix for a second review that day. Preserve earlier folders. Carry forward the supporting Planning, Review, References and Baseline files used by that version. Add new evidence and update the relevant links. Set the live archive field to the new folder name. Copy the current index.html and Progress.js into that folder. Create SHA256.txt from all snapshot files except itself, with paths relative to the snapshot.
4. Open the current and dated trackers, test filters and links, and verify that the earlier checksums still match. Keep future supporting files relative to the archive so it can be moved. The archive and current tracker live under Docs/Campaign. Include this directory in normal project backups or version control.

Use the existing Communication.txt exclusively for approved Unreal assignments. The coordinator records results here. The tracker does not run a watcher or change project state.
