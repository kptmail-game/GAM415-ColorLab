"""Apply readable concrete panel surfaces and dynamic lighting to Relay Station."""
import unreal as u
ml=u.MaterialEditingLibrary
level=u.get_editor_subsystem(u.LevelEditorSubsystem)
level.load_level('/Game/Week5/L_RelayStation')
m=u.load_asset('/Game/Week5/M_Wall')
ml.delete_all_material_expressions(m)
position=ml.create_material_expression(m,u.MaterialExpressionWorldPosition,-550,0)
pattern=ml.create_material_expression(m,u.MaterialExpressionCustom,-300,0)
arg=u.CustomInput();arg.set_editor_property('input_name','P')
pattern.set_editor_property('inputs',[arg])
pattern.set_editor_property('output_type',u.CustomMaterialOutputType.CMOT_FLOAT3)
pattern.set_editor_property('code','''
float3 cell = abs(frac(P / float3(200,200,100)) - 0.5);
float vertical = max(cell.x,cell.y);
float seam = max(step(0.485,vertical),step(0.48,cell.z));
float grain = frac(sin(dot(floor(P*2),float3(12.9898,78.233,37.719)))*43758.5453);
return lerp(float3(0.28,0.33,0.38)*(0.92+0.08*grain),float3(0.18,0.23,0.28),seam);
''')
assert ml.connect_material_expressions(position,'',pattern,'P')
assert ml.connect_material_property(pattern,'',u.MaterialProperty.MP_BASE_COLOR)
# A small ambient floor keeps panel detail visible even in fully occluded corners.
ambient=ml.create_material_expression(m,u.MaterialExpressionMultiply,0,160)
ambient.set_editor_property('const_b',0.12)
ml.connect_material_expressions(pattern,'',ambient,'A')
ml.connect_material_property(ambient,'',u.MaterialProperty.MP_EMISSIVE_COLOR)
rough=ml.create_material_expression(m,u.MaterialExpressionConstant,0,300)
rough.set_editor_property('r',0.85);ml.connect_material_property(rough,'',u.MaterialProperty.MP_ROUGHNESS)
ml.recompile_material(m);u.EditorAssetLibrary.save_loaded_asset(m)
actors=u.get_editor_subsystem(u.EditorActorSubsystem)
for obj in actors.get_all_level_actors():
 name=obj.get_actor_label()
 yaw=None
 if name in ['Portal A to Orange Relay','Portal A to Orange Relay header','RELAY A','RELAY B','WALK INTO THE BLUE GATE']:yaw=180
 if name in ['Portal B to Blue Relay','Portal B to Blue Relay header']:yaw=-90
 if name in ['ORANGE RELAY EXIT','SCULPTING GARDEN']:yaw=90
 if yaw is not None:obj.set_actor_rotation(u.Rotator(pitch=0,yaw=yaw,roll=0),False)
 if isinstance(obj,u.DirectionalLight):obj.set_actor_rotation(u.Rotator(pitch=-55,yaw=-30,roll=0),False)
 if isinstance(obj,u.Light):
  obj.light_component.set_mobility(u.ComponentMobility.MOVABLE)
 if isinstance(obj,u.SkyLight):
  obj.light_component.set_editor_property('real_time_capture',True)
  obj.light_component.set_editor_property('intensity',0.6)
# Broad room fills illuminate the wall faces that are in direct-sun shadow.
# Leave a real opening beneath the editable terrain so digging never reveals a flat floor.
cube=u.load_asset('/Engine/BasicShapes/Cube');floor=u.load_asset('/Game/Week5/M_Floor')
pieces=[('RELAY B floor',(3700,0,-25),(1400,2400,50)),
 ('Garden east walkway',(5175,0,-25),(450,2400,50)),
 ('Garden south walkway',(4675,-1025,-25),(550,350,50)),
 ('Garden north walkway',(4675,670,-25),(550,1060,50)),
 ('Garden pit bottom',(4675,-355,-975),(550,990,50))]
for name,pos,size in pieces:
 obj=next((o for o in actors.get_all_level_actors() if o.get_actor_label()==name),None)
 if obj is None:obj=actors.spawn_actor_from_class(u.StaticMeshActor,u.Vector(*pos))
 obj.set_actor_label(name);obj.set_actor_location(u.Vector(*pos),False,False)
 obj.static_mesh_component.set_static_mesh(cube);obj.static_mesh_component.set_material(0,floor)
 obj.set_actor_scale3d(u.Vector(*(v/100 for v in size)))
for cx in [0,4200]:
 light=next((o for o in actors.get_all_level_actors() if isinstance(o,u.PointLight) and abs(o.get_actor_location().x-cx)<1),None)
 if light is None:light=actors.spawn_actor_from_class(u.PointLight,u.Vector(cx,0,650))
 light.set_actor_label('Relay room soft fill')
 comp=light.light_component;comp.set_mobility(u.ComponentMobility.MOVABLE)
 comp.set_editor_property('intensity_units',u.LightUnits.LUMENS)
 comp.set_editor_property('intensity',1200)
 comp.set_editor_property('attenuation_radius',2400)
 comp.set_editor_property('source_radius',200)
 comp.set_editor_property('cast_shadows',False)
level.save_current_level();u.log('WEEK5_LIGHTING_COMPLETE')

