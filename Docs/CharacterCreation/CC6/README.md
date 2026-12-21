# CC.6 animation handoff

Start with the [five-page guide](CC6-Animation-Handoff.pdf) or the [editable guide](CC6-Animation-Handoff.md). The lab uses the Blackpine player. Both MetaHumans are full-scale references awaiting animation retargeting.

## Run the lab

1. Use a clean checkout of `character-creation` with Git LFS installed. With Unreal closed, run `git lfs pull` from the repository root. The lab and both rigs are already on this branch.
2. Open `SurvivorDemo.uproject` in UE 5.8 and open `/Game/Survivor/CharacterCreation/CC6/Maps/Lvl_CC6_AnimationLab`.
3. Play from Player Start and record the mannequin on the [test course](Captures/Course.png). Use a duplicate map and a separate test branch for animation changes.
4. Preview the idle and forward walk on each body. Check the feet, hands and narrow gate first. Return a copy of the [test log](Animation-Test-Log.csv) with front and side clips and any failures.

![Both MetaHuman references at native scale](Captures/References.png)

## Reference files

- [Bone comparison](Bone-Crosswalk.csv) and [socket comparison](Socket-Crosswalk.csv)
- [Backpack and weapon stow settings](Pack-Stow-Reference.csv)
- [Lab package paths and SHA-256 hashes](Lab-Packages.csv) for the 629 Unreal packages in the handoff
- PIE captures of the [playable baseline](Captures/Player.png), [narrow gate](Captures/Gate.png) and [indoor camera](Captures/Indoor.png)

The CC.5 selection menu is at `/Game/Survivor/CharacterCreation/CC5/Maps/Lvl_CharacterCreation_CC5`. Its jackets are static preview meshes. Use the assembled skeletal outfits for the first motion tests.
