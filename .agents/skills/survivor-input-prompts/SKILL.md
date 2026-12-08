---
name: survivor-input-prompts
description: Use when adding or changing SurvivorDemo UI that tells the player which button to press, hold, or release for an interaction or action.
---

# Survivor input prompts

Show the Fab glyph for the bound button alongside a short action label. Preserve the gesture when it matters, such as “Hold to heal”. Check the input mapping and the condition that makes the action available. Status messages such as “Health full” can stand alone.

Find the matching texture under `/Game/Fab/PCKeyboardMouseIconPack/Textures`. For left mouse use `T_MouseLeftClick`. In `/Game/Survivor/Interaction/UI/BP_InteractionHUD`, the quick-use `WheelText` function accepts `[MouseLeft]Hold to heal` and centers the glyph and label together. For other Canvas HUD prompts, see `DrawTreatmentPrompt` for a scaled and tinted glyph. In a widget, use the same texture in an Image beside the action label.

Check the prompt wherever the player encounters the action, including selection and equipped states when applicable. In play, verify that the displayed button performs the action and that the glyph follows the prompt’s visibility and scale.
