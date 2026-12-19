---
name: survivor-inventory-icons
description: Use whenever adding a collectible item to SurvivorDemo inventory, changing its world mesh or appearance, or fixing missing or mismatched art in inventory, quick use, the HUD wheel, or a drag preview. Generate the icon with BP_IconGenerator and verify the saved data asset and every applicable UI path.
---

# Inventory item icons

Every new inventory item needs an icon generated through the project's Blueprint workflow. Treat icon generation, assignment and visible UI verification as part of adding the item. Use the same saved Texture2D for every view. Preserve existing item eligibility, stack limits and transfer behavior.

## Generate and save

1. Trace the pickup's ItemDefinition to its live data asset. Confirm ItemID, Category, WorldMesh and any equipment type. Finish assigning the visible materials before capture. Check that the inventory lookup resolves this same definition.
2. In the Content Browser select only the intended **data assets**. Run GenerateMeshIcons on `/Game/Survivor/UI/Tools/BP_IconGenerator`. It calls `item_mesh_icons.generate_selected()` in `Content/Python/item_mesh_icons.py`. The static mesh route alone skips assignment. For scripted editor work, invoke the same generator on the specific definition with `item_mesh_icons.generate(asset)` when a selection-based run is impractical.
3. Verify supported inputs. The selection filter accepts PDA_ItemDefinition_C and the healing consumable class. WorldMesh must resolve to a StaticMesh. If a new definition class is skipped or the capture is blank, support it in the generator and regenerate. Keep other category branches intact. Adjust framing in the generator when the art clips or wastes space.
4. Read back **InventoryIcon** on the saved definition and open the referenced Texture2D. Confirm the silhouette, orientation, transparency and current materials. Verify the UI texture group and TC_EditorIcon compression. The generator strips DA_ and prefixes T_Icon_. Most outputs live in `/Game/Survivor/UI/Inventory/Icons/Generated`. Healing items use the definition's Icons subfolder and Port Meridian ammo uses the mesh folder. Check the full package path because duplicate short names exist. Saved/ItemIcons contains staging images.
5. Save the texture and definition, reload and verify the reference survives. Include both packages when delivering a new item. For an existing item, regenerate after changing the mesh, materials or capture framing and check the thumbnail again.

## Trace missing art

For a new item verify WBP_Inventory.ItemCatalog, BP_InventoryComponent.InventoryDefinitions and the InventoryComponent template on BP_InventoryPlayerController. A stale template can leave the item visible in the backpack but prevent quick-use transfers. Check the owning player's component in PIE. The lit Molotov and pipe bomb renders come from Tools/Unreal/IconSources. The Molotov uses T_Icon_Molotov_Amber.

Paths below are relative to `/Game/Survivor/`. Inspect the runtime definition, texture and brush at the first view that fails. Avoid per-widget copies and hardcoded item-specific texture overrides.

| View | Trace |
| --- | --- |
| Backpack and equipment | In UI/Inventory/Widgets/WBP_Inventory follow RefreshInventory from ItemIDs through InventoryIcon and ResolvedIcon to SetBrushFromTexture and FitInventoryArt. Check RefreshEquipment separately for equippable items. Look for later brush resets, hidden frames and fallback white squares. |
| Quick-use slots and HUD | Follow WBP_Inventory.RefreshQuickUse from QuickUseItems to QuickUseIcons. In Interaction/UI/BP_InteractionHUD check DrawQuickUse, DrawQuickWheel and DrawFittedWheelIcon. Check the actual slot definition and aspect ratio. |
| Drag picture | Follow PrepareItemDrag or PreparePointerItemDrag, ResolveDragItem and OnDragDetected. Pass the source definition's InventoryIcon into DragTexture on the visible UI/Inventory/DragDrop/WBP_InventoryDragVisual. Verify SetBrushFromTexture and FitDragArt. The proxy and cursor visual are separate. Preserve expected ID, quantity, instance and layout checks. |

## Verify in play

Collect the item, inspect the backpack, drag it and cancel, then complete a legal drop. For quick-use items, assign a slot, inspect the slot, HUD and open wheel, then drag back to inventory. Test a multi-item stack when supported. Check that counts overlay the picture and that clearing or reusing a slot removes the prior icon. Reopen inventory to catch stale brushes. For multiplayer changes check the owning client. Report which views were observed and any that remain untested.
