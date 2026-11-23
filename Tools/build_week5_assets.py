"""Build Relay Station: two walkable rooms, a courtyard and linked live-view portals."""
import unreal as u
folder='/Game/Week5';u.EditorAssetLibrary.make_directory(folder)
tools=u.AssetToolsHelpers.get_asset_tools();ml=u.MaterialEditingLibrary

def material(name,color,glow=0):
 m=u.load_asset(folder+'/'+name) or tools.create_asset(name,folder,u.Material,u.MaterialFactoryNew())
 ml.delete_all_material_expressions(m)
 c=ml.create_material_expression(m,u.MaterialExpressionConstant3Vector,-250,0)
 c.set_editor_property('constant',u.LinearColor(*color,1));ml.connect_material_property(c,'',u.MaterialProperty.MP_BASE_COLOR)
 if glow:ml.connect_material_property(c,'',u.MaterialProperty.MP_EMISSIVE_COLOR)
 ml.recompile_material(m);u.EditorAssetLibrary.save_loaded_asset(m);return m
floor=material('M_Floor',(.09,.12,.15));wall=material('M_Wall',(.22,.27,.32))
blue=material('M_Blue',(.02,.5,1),1);orange=material('M_Orange',(1,.22,.025),1)
crate=material('M_Crate',(.30,.19,.09));white=material('M_White',(.75,.8,.85),1)
p=u.load_asset(folder+'/M_Portal') or tools.create_asset('M_Portal',folder,u.Material,u.MaterialFactoryNew())
ml.delete_all_material_expressions(p);p.set_editor_property('two_sided',True)
p.set_editor_property('shading_model',u.MaterialShadingModel.MSM_UNLIT)
sample=ml.create_material_expression(p,u.MaterialExpressionTextureSampleParameter2D,-200,0)
sample.set_editor_property('parameter_name','PortalView')
sample.set_editor_property('texture',u.load_asset('/Engine/EngineResources/DefaultTexture'))
screen=ml.create_material_expression(p,u.MaterialExpressionScreenPosition,-450,0)
assert ml.connect_material_expressions(screen,'ViewportUV',sample,'')
assert ml.connect_material_property(sample,'RGB',u.MaterialProperty.MP_EMISSIVE_COLOR)
ml.recompile_material(p);u.EditorAssetLibrary.save_loaded_asset(p)
level=u.get_editor_subsystem(u.LevelEditorSubsystem)
level.new_level(folder+'/L_RelayStation')
a=u.get_editor_subsystem(u.EditorActorSubsystem)
cube=u.load_asset('/Engine/BasicShapes/Cube')
def block(name,pos,size,mat):
 obj=a.spawn_actor_from_class(u.StaticMeshActor,u.Vector(*pos));obj.set_actor_label(name)
 obj.static_mesh_component.set_static_mesh(cube);obj.set_actor_scale3d(u.Vector(*(v/100 for v in size)))
 obj.static_mesh_component.set_material(0,mat);return obj
def label(text,pos,yaw,color):
 obj=a.spawn_actor_from_class(u.TextRenderActor,u.Vector(*pos),u.Rotator(pitch=0,yaw=yaw,roll=0));obj.set_actor_label(text)
 obj.text_render.set_text(text);obj.text_render.set_world_size(38);obj.text_render.set_text_render_color(color)
 return obj
# Both rooms have floors at z=0, walls, cover, and a clear walking route to each gate.
for cx,accent,name in [(0,blue,'RELAY A'),(4200,orange,'RELAY B')]:
 block(name+' floor',(cx,0,-25),(2400,2400,50),floor)
 for y in [-1200,1200]:block(name+' side wall',(cx,y,200),(2400,40,400),wall)
 for x in [-1200,1200]:block(name+' end wall',(cx+x,0,200),(40,2400,400),wall)
 for y in [-1160,1160]:block(name+' illuminated trim',(cx,y,30),(2300,12,18),accent)
 for x,y in [(-650,-550),(400,-650),(-500,650)]:
  block(name+' cover',(cx+x,y,65),(180,180,130),crate)
  block(name+' cover top',(cx+x,y,133),(190,190,8),accent)
 for x in [-1000,1000]:
  for y in [-1000,1000]:block(name+' support',(cx+x,y,200),(65,65,400),wall)
 label(name,(cx+1100,-450,280),180,u.Color(210,230,255,255))
# Portals have deliberately different orientations to demonstrate exit-facing rotation.
cls=u.load_class(None,'/Script/ColorLab415.PortalGate')
def gate(name,pos,yaw,mat,destination):
 obj=a.spawn_actor_from_class(cls,u.Vector(*pos),u.Rotator(pitch=0,yaw=yaw,roll=0));obj.set_actor_label(name)
 obj.set_editor_property('portal_material',p);obj.set_editor_property('destination_name',destination)
 import math
 normal=(math.cos(math.radians(yaw)),math.sin(math.radians(yaw)))
 right=(-normal[1],normal[0])
 for side in [-1,1]:
  col=block(name+' frame',(pos[0]+right[0]*125*side,pos[1]+right[1]*125*side,160),(30,30,340),mat)
 top=block(name+' header',(pos[0],pos[1],330),(30,280,25),mat);top.set_actor_rotation(u.Rotator(pitch=0,yaw=yaw,roll=0),False)
 return obj
pa=gate('Portal A to Orange Relay',(750,0,160),180,blue,'Orange Relay')
pb=gate('Portal B to Blue Relay',(4200,750,160),-90,orange,'Blue Relay')
pa.set_editor_property('linked_portal',pb);pb.set_editor_property('linked_portal',pa)
label('WALK INTO THE BLUE GATE',(700,-450,220),180,u.Color(70,180,255,255))
label('ORANGE RELAY EXIT',(3900,-1050,250),90,u.Color(255,170,60,255))
# Ground-level sculpting area within room B, with a shallow terrain and no elevated platform.
t=a.spawn_actor_from_class(u.load_class(None,'/Script/ColorLab415.ProceduralTerrain'),u.Vector(4400,-850,5))
t.set_actor_label('Ground level sculpting garden')
t.set_editor_property('x_size',10);t.set_editor_property('y_size',18);t.set_editor_property('cell_size',55)
t.set_editor_property('height',75);t.set_editor_property('depth',35);t.set_editor_property('radius',160)
t.set_editor_property('surface_material',u.load_asset('/Game/Week4/M_Terrain'));t.rebuild()
label('SCULPTING GARDEN',(4750,-1000,200),90,u.Color(255,220,180,255))
# Fixed exposure avoids the washed-out appearance of the earlier open platform.
post=a.spawn_actor_from_class(u.PostProcessVolume,u.Vector(0,0,0));post.set_editor_property('unbound',True)
settings=post.get_editor_property('settings')
settings.set_editor_property('override_auto_exposure_min_brightness',True);settings.set_editor_property('override_auto_exposure_max_brightness',True)
settings.set_editor_property('auto_exposure_min_brightness',1);settings.set_editor_property('auto_exposure_max_brightness',1)
post.set_editor_property('settings',settings)
sun=a.spawn_actor_from_class(u.DirectionalLight,u.Vector(0,0,1000),u.Rotator(pitch=-55,yaw=-30,roll=0));sun.light_component.set_editor_property('intensity',5)
sky=a.spawn_actor_from_class(u.SkyLight,u.Vector(0,0,1000));sky.light_component.set_editor_property('intensity',1)
a.spawn_actor_from_class(u.SkyAtmosphere,u.Vector(0,0,0))
a.spawn_actor_from_class(u.PlayerStart,u.Vector(-550,0,100),u.Rotator(0,0,0))
world=u.get_editor_subsystem(u.UnrealEditorSubsystem).get_editor_world()
world.get_world_settings().set_editor_property('default_game_mode',u.load_class(None,'/Script/ColorLab415.PortalLabMode'))
level.save_current_level();u.log('WEEK5_ASSETS_COMPLETE')

