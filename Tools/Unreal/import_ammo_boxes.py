"""Run with py Tools/Unreal/import_ammo_boxes.py in the SurvivorDemo editor."""
import importlib
import time
from pathlib import Path

import unreal as u
import item_mesh_icons

SOURCE = Path.home() / "workspace/GameAssets/QuickUse/Ammo/Ammunition"
DEST = "/Game/Survivor/Items/Ammo/PortMeridian"
BOXES = {
    "Handgun": ("Handgun_9mm", "9mm", 12.48),
    "Revolver": ("Revolver", "38", 13.28),
    "AR4": ("Rifle_556", "556", 14.28),
    "KA47": ("Rifle_762", "762", 14.48),
    "Shotgun": ("Shotgun_12Gauge", "12GA", 16.08),
}
MAPS = {
    "BaseColor": ("MP_BASE_COLOR", "SAMPLERTYPE_COLOR"),
    "Normal": ("MP_NORMAL", "SAMPLERTYPE_NORMAL"),
    "Metallic": ("MP_METALLIC", "SAMPLERTYPE_MASKS"),
    "Roughness": ("MP_ROUGHNESS", "SAMPLERTYPE_MASKS"),
    "AmbientOcclusion": ("MP_AMBIENT_OCCLUSION", "SAMPLERTYPE_MASKS"),
}
lib = u.EditorAssetLibrary
tools = u.AssetToolsHelpers.get_asset_tools()
matlib = u.MaterialEditingLibrary


def files(family, label):
    folder = SOURCE / family
    yield folder / "Exports" / f"{label} Closed box.fbx"
    for channel in MAPS:
        yield folder / "Textures" / f"{family} Field stock_{channel}.png"


def save(obj):
    if not lib.save_loaded_asset(obj, False):
        raise RuntimeError(f"Can't save {obj.get_path_name()}")


def load_source(path, folder, name, cls):
    package = folder + "/" + name
    if lib.does_asset_exist(package):
        result = u.load_asset(package)
    else:
        task = u.AssetImportTask()
        task.filename, task.destination_path, task.destination_name = str(path), folder, name
        task.automated = True
        if cls == u.StaticMesh:
            opts = u.FbxImportUI()
            opts.set_editor_property("automated_import_should_detect_type", False)
            opts.set_editor_property("mesh_type_to_import", u.FBXImportType.FBXIT_STATIC_MESH)
            for attr in ("import_as_skeletal", "import_materials", "import_textures"):
                opts.set_editor_property(attr, False)
            data = opts.get_editor_property("static_mesh_import_data")
            data.set_editor_property("combine_meshes", True)
            data.set_editor_property("bGenerateLightmapUVs", False)
            task.factory, task.options = u.FbxFactory(), opts
        tools.import_asset_tasks([task])
        result = next((obj for obj in task.get_objects() if isinstance(obj, cls)), None)
    if not isinstance(result, cls):
        raise RuntimeError(f"Import failed for {path}")
    return result


def build_box(key, family, label, length):
    folder = DEST + "/" + family
    paths = files(family, label)
    mesh = load_source(next(paths), folder, "SM_" + key + "Box", u.StaticMesh)
    bounds = mesh.get_bounding_box()
    size = bounds.max - bounds.min
    if abs(max(size.x, size.y, size.z) - length) > .25:
        raise ValueError(f"Unexpected box size for {key}: {size}")
    name = "M_" + key + "Box"
    package = folder + "/" + name
    if lib.does_asset_exist(package):
        mat = u.load_asset(package)
    else:
        mat = tools.create_asset(name, folder, u.Material, u.MaterialFactoryNew())
        for i, (channel, path) in enumerate(zip(MAPS, paths)):
            tex = load_source(path, folder, f"T_{key}Box_{channel}", u.Texture2D)
            if channel == "Normal":
                tex.set_editor_property("compression_settings", u.TextureCompressionSettings.TC_NORMALMAP)
                tex.set_editor_property("flip_green_channel", True)
            elif channel != "BaseColor":
                tex.set_editor_property("compression_settings", u.TextureCompressionSettings.TC_MASKS)
            tex.set_editor_property("srgb", channel == "BaseColor")
            save(tex)
            prop, sampler = MAPS[channel]
            node = matlib.create_material_expression(mat, u.MaterialExpressionTextureSample, -450, i*300)
            node.set_editor_property("texture", tex)
            node.set_editor_property("sampler_type", getattr(u.MaterialSamplerType, sampler))
            output = "RGB" if channel in ("Normal", "BaseColor") else "R"
            if not matlib.connect_material_property(node, output, getattr(u.MaterialProperty, prop)):
                raise RuntimeError(f"Failed to connect {channel}")
        matlib.recompile_material(mat)
        save(mat)
    for i in range(len(mesh.get_editor_property("static_materials"))):
        mesh.set_material(i, mat)
    save(mesh)
    return mesh


def install():
    if u.EditorLevelLibrary.get_pie_worlds(False):
        raise RuntimeError("Stop PIE before importing.")
    for family, label, _ in BOXES.values():
        for path in files(family, label):
            if not path.is_file():
                raise FileNotFoundError(path)
    items = [u.load_asset(f"/Game/Survivor/Items/Definitions/Ammo/DA_{key}Ammo") for key in BOXES]
    previous = [(a.get_editor_property("WorldMesh"), a.get_editor_property("InventoryIcon")) for a in items]
    generator = u.load_asset("/Game/Survivor/UI/Tools/BP_IconGenerator")
    importlib.reload(item_mesh_icons)
    flag = "Interchange.FeatureFlags.Import.FBX"
    initial = u.SystemLibrary.get_console_variable_int_value(flag)
    try:
        u.SystemLibrary.execute_console_command(None, flag + " 0")
        meshes = [build_box(key, *spec) for key, spec in BOXES.items()]
    finally:
        u.SystemLibrary.execute_console_command(None, f"{flag} {initial}")
    u.SystemLibrary.execute_console_command(None, "AssetCompilingManager.FinishAllCompilation")
    old = [a.get_path_name() for a in u.EditorUtilityLibrary.get_selected_assets()]
    lib.sync_browser_to_objects([a.get_path_name() for a in items])
    start = time.monotonic()

    def bake(dt):
        if time.monotonic() - start < 2:
            return
        if set(u.EditorUtilityLibrary.get_selected_assets()) != set(items):
            if time.monotonic() - start < 30:
                return
            u.unregister_slate_post_tick_callback(handle)
            raise RuntimeError("Content Browser selection changed. No ammo definitions updated.")
        u.unregister_slate_post_tick_callback(handle)
        try:
            for item, mesh in zip(items, meshes):
                item.set_editor_property("WorldMesh", mesh)
            u.get_default_object(generator.generated_class()).call_method("GenerateMeshIcons", ())
            for item, mesh in zip(items, meshes):
                icon = item.get_editor_property("InventoryIcon")
                if (item.get_editor_property("WorldMesh") != mesh or
                        icon.get_name() != "T_Icon_" + item.get_name()[3:] or
                        (icon.blueprint_get_size_x(), icon.blueprint_get_size_y()) != (512, 320)):
                    raise RuntimeError(f"Invalid generated icon for {item.get_name()}")
                save(item)
            u.log("Port Meridian ammo installed. Five meshes and five BP_IconGenerator icons verified.")
        except Exception:
            for item, (mesh, icon) in zip(items, previous):
                item.set_editor_property("WorldMesh", mesh)
                item.set_editor_property("InventoryIcon", icon)
                save(item)
            raise
        finally:
            if old:
                lib.sync_browser_to_objects(old)

    handle = u.register_slate_post_tick_callback(bake)


install()
