"""Creates the material of the glowing enemies in the Multi-Hack: one colour, visible through walls."""
import unreal

directory, name = "/Game/MultiHack", "M_MultiHackGlow"
if unreal.EditorAssetLibrary.does_asset_exist(f"{directory}/{name}"):
    raise SystemExit(0)
edit = unreal.MaterialEditingLibrary
asset = unreal.AssetToolsHelpers.get_asset_tools().create_asset(name, directory, unreal.Material, unreal.MaterialFactoryNew())
asset.set_editor_property("blend_mode", unreal.BlendMode.BLEND_TRANSLUCENT)
asset.set_editor_property("shading_model", unreal.MaterialShadingModel.MSM_UNLIT)
asset.set_editor_property("disable_depth_test", True)
asset.set_editor_property("used_with_skeletal_mesh", True)
color = edit.create_material_expression(asset, unreal.MaterialExpressionVectorParameter, -600, 0)
color.set_editor_property("parameter_name", "Color")
color.set_editor_property("default_value", unreal.LinearColor(1, 0.3, 0.25, 1))
rim = edit.create_material_expression(asset, unreal.MaterialExpressionFresnel, -600, 250)
rim.set_editor_property("exponent", 1.6)
rim.set_editor_property("base_reflect_fraction", 0.3)
edit.connect_material_property(color, "", unreal.MaterialProperty.MP_EMISSIVE_COLOR)
edit.connect_material_property(rim, "", unreal.MaterialProperty.MP_OPACITY)
edit.recompile_material(asset)
if not unreal.EditorAssetLibrary.save_loaded_asset(asset, only_if_is_dirty=False):
    raise RuntimeError("material not saved")
