/******************************************************************************/
#pragma once

#define bool Bool // boolean value (8-bit)

#define char8 Char8 //  8-bit character
#define char  Char  // 16-bit character

#define sbyte  I8  //  8-bit   signed integer
#define  byte  U8  //  8-bit unsigned integer
#define  short I16 // 16-bit   signed integer
#define ushort U16 // 16-bit unsigned integer
#define  int   I32 // 32-bit   signed integer
#define uint   U32 // 32-bit unsigned integer
#define  long  I64 // 64-bit   signed integer
#define ulong  U64 // 64-bit unsigned integer

#define flt Flt // 32-bit floating point
#define dbl Dbl // 64-bit floating point

#define  ptr  Ptr // universal pointer
#define cptr CPtr // universal pointer to const data

#define cchar8 CChar8 // const Char8
#define cchar  CChar  // const Char16

#define  intptr  IntPtr //   signed integer capable of storing full memory address
#define uintptr UIntPtr // unsigned integer capable of storing full memory address

#define class struct // Code Editor "class" is a C++ "struct"
/******************************************************************************/
// DEFINES
#define STEAM   0
#define OPEN_VR 0
/******************************************************************************/
/******************************************************************************/
// CLASSES
/******************************************************************************/
class AttackProj;
class BaseCharacter;
class BaseSpell;
class BasicSpellParticles;
struct Beam;
class BeamCutsCallback;
class BeamSpell;
class BeamSpellParticles;
struct BtnDesc;
class CameraManager;
class Demon;
class DialogBox;
struct DialogOpt;
class ElemGui;
class ElemParticles;
class Enemy;
class EnemySpawnTrigger;
class EnemySpawner;
struct FireballimpactParticles;
class FlickerFlameLight;
class Follower;
class GameGui;
class Ghost;
class Interactable;
struct InterfaceTextNode;
class InvisibleWall;
struct LavaBlock;
class LevelChangeTrigger;
struct Line;
struct LineNode;
struct LocalFog;
class MagicFireflies;
class MainTower;
class MeleeFollower;
struct Name;
class ObjSpell;
class Orc;
class PauseMenu;
class Player;
class PlayerProj;
class PlayerProjHitDetection;
class ProjHitDetection;
class ProjSpell;
class RangedFollower;
class RangedMinion;
class SelectWheel;
class SelectWheelBtn;
class SettingsMenu;
class ShieldBeamFanSpell;
struct ShieldPiece;
class ShieldSpell;
class Skele;
class SparksParticles;
class Spell;
struct SpellElems;
struct Term;
namespace GraphicsMenu
{
   struct Option;
} // namespace GraphicsMenu
namespace Keys
{
   struct Key;
} // namespace Keys
/******************************************************************************/
// ENUMS
/******************************************************************************/
enum CAMERA_MODE
{
   ActionCam   ,
   StaticCam   ,
   WizardCam   ,
   CinematicCam,
};
/******************************************************************************/
enum CASTING_STATE
{
   HasEmptySpell,
   IsCasting    ,
   NoSpell      ,
};
/******************************************************************************/
enum CHAR_MOVE_STATE
{
   Walking ,
   Running ,
   Standing,
   None    ,
};
/******************************************************************************/
enum CHAR_SELECTION
{
   Selected   ,
   NotSelected,
};
/******************************************************************************/
enum CHAR_STATE
{
   Idle            ,
   PlayerControlled,
   AutomaticAction ,
};
/******************************************************************************/
enum CONTROL_SCHEME
{
   Click    ,
   TwinStick,
};
/******************************************************************************/
enum CUSTOM_ACTOR_GROUPS : byte
{
   EnvGroup  ,
   ObjGroup  ,
   CharGroup ,
   EnemyGroup,
};
/******************************************************************************/
enum CUSTOM_AG : Byte
{
   PLAYER_AG   = 1,
   ENV_AG      = 2,
   ENEMY_AG    = 3,
   OBJECT_AG   = 4,
   HELPER_AG   = 5,
   PROJ_AG     = 6,
   SHIELD_AG   = 7,
   FOLLOWER_AG = 8,
   
   BEAM_TRIGGER_AG            = 9, 
   SHIELD_BEAM_TRIGGER_AG     = 10,
   ENEMY_SPAWNER_TRIGGER_AG   = 11
};
/******************************************************************************/
enum ENEMY_STATE
{
   IdleStateEnemy     ,
   AttackingStateEnemy,
   FollowingStateEnemy,
   DeadStateEnemy     ,
};
/******************************************************************************/
enum ENEMY_TYPE
{
   NoEnemyType     ,
   MeleeMinionType ,
   RangedMinionType,
};
/******************************************************************************/
enum FOLLOWER_STATE
{
   IdleStateFollower     ,
   FollowingStateFollower,
   AttackingStateFollower,
};
/******************************************************************************/
enum GAMEPLAY_STATE
{
   RUNNING,
   PAUSE  ,
   QUIT   ,
};
/******************************************************************************/
enum OBJ_TYPE // Object Class Types
{
   OBJ_BASE_ENEMY         ,
   OBJ_BASE_FOLLOWER      ,
   OBJ_BEAM_PARTICLES     ,
   OBJ_CONE_LIGHT         ,
   OBJ_DEMON              ,
   OBJ_ENEMY_SPAWNER      ,
   OBJ_ENEMY_SPAWN_TRIGGER,
   OBJ_FLICKER_FLAME      ,
   OBJ_GHOST              ,
   OBJ_INTERACTABLE       ,
   OBJ_LAVA               ,
   OBJ_LEVEL_CHANGE       ,
   OBJ_LOCAL_FOG          ,
   OBJ_MAGIC_FIREFLIES    ,
   OBJ_MAIN_TOWER         ,
   OBJ_MELEE_FOLLOWER     ,
   OBJ_ORC                ,
   OBJ_PARTICLES          ,
   OBJ_PLAYER             ,
   OBJ_POINT_LIGHT        ,
   OBJ_RANGED_FOLLOWER    ,
   OBJ_RANGED_MINION      ,
   OBJ_SHIELD_PIECE       ,
   OBJ_SKELE              ,
   OBJ_WALL_INVIS         ,
   OBJ_WIZARD             ,
};
/******************************************************************************/
enum RESIST_TYPE
{
};
/******************************************************************************/
enum SPELL_ELEMENT
{
   WaterElem ,
   FireElem  ,
   GroundElem,
   EnergyElem,
};
/******************************************************************************/
enum SPELL_ENTRY
{
   WATER_ENTRY ,
   FIRE_ENTRY  ,
   GROUND_ENTRY,
   ENERGY_ENTRY,
   BEAM_ENTRY  ,
   SHIELD_ENTRY,
   SPREAD_ENTRY,
};
/******************************************************************************/
enum SPELL_SHAPE
{
   ShieldShape       ,
   BeamShape         ,
   FanShape          ,
   BasicShape        ,
   ShieldBeamShape   ,
   ShieldFanShape    ,
   BeamFanShape      ,
   ShieldBeamFanShape,
   NoShape           ,
};
/******************************************************************************/
enum SPELL_VISUALS
{
   RedFireball ,
   BlueFireball,
};
/******************************************************************************/
enum SpellElement
{
   WATER,
   FIRE,
   GROUND,
   ENERGY
};
/******************************************************************************/
enum TRIGGER_TYPE
{
   ShieldBeamTrigger  ,
   EnemySpawnerTrigger,
   NoTypeTrigger      ,
};
/******************************************************************************/
enum WIZARD_STATE
{
   IDLE       ,
   IDLE_CAST  ,
   WALK       ,
   WALK_CAST  ,
   RUN        ,
   RUN_CAST   ,
   TALK       ,
   DEATH      ,
   ATTACK     ,
   ATTACK_HOLD,
};
/******************************************************************************/
enum WIZ_CONTROL_SCHEME
{
   MouseScheme   ,
   KeyboardScheme,
   CustomScheme  ,
};
/******************************************************************************/
enum lvl
{
   one, two, three, four
};
/******************************************************************************/
namespace Keys{
/******************************************************************************/
   enum MS : int
   {
      MS_LEFT     = 0,
      MS_RIGHT    = 1,
      MS_MIDDLE   = 2
   };
/******************************************************************************/
} // namespace Keys
/******************************************************************************/
// CONSTANTS
/******************************************************************************/
const int           APP_BUILD             =1;
const bool          EMBED_ENGINE_DATA     =(false && !WINDOWS_NEW && !MOBILE && !WEB);
namespace Global
{
   const int      SPELL_ENTRY_LIMIT = 5;
} // namespace Global
const int           PROJECT_COMPRESS_LEVEL=16;
const bool          PUBLISH               =true;
/******************************************************************************/
/******************************************************************************/
// CLASSES
/******************************************************************************/
#include "@Term.h"
#include "@SpellElems.h"
#include "@Spell.h"
#include "@ShieldPiece.h"
#include "@SettingsMenu.h"
#include "@SelectWheelBtn.h"
#include "@SelectWheel.h"
#include "@ProjHitDetection.h"
#include "@PlayerProjHitDetection.h"
#include "@PauseMenu.h"
#include "@ObjSpell.h"
#include "@Name.h"
#include "@MainTower.h"
#include "@MagicFireflies.h"
#include "@LocalFog.h"
#include "@LineNode.h"
#include "@Line.h"
#include "@LevelChangeTrigger.h"
#include "@LavaBlock.h"
#include "@Keys.Key.h"
#include "@InvisibleWall.h"
#include "@InterfaceTextNode.h"
#include "@Interactable.h"
#include "@GraphicsMenu.Option.h"
#include "@GameGui.h"
#include "@FlickerFlameLight.h"
#include "@EnemySpawnTrigger.h"
#include "@EnemySpawner.h"
#include "@ElemParticles.h"
#include "@ElemGui.h"
#include "@DialogOpt.h"
#include "@DialogBox.h"
#include "@CameraManager.h"
#include "@BtnDesc.h"
#include "@BeamSpellParticles.h"
#include "@BeamCutsCallback.h"
#include "@BasicSpellParticles.h"
#include "@BaseSpell.h"
#include "@BaseCharacter.h"
#include "@AttackProj.h"
#include "@PlayerProj.h"
#include "@Enemy.h"
#include "@Player.h"
#include "@ShieldSpell.h"
#include "@Orc.h"
#include "@SparksParticles.h"
#include "@Demon.h"
#include "@RangedMinion.h"
#include "@BeamSpell.h"
#include "@Ghost.h"
#include "@Beam.h"
#include "@ProjSpell.h"
#include "@Follower.h"
#include "@ShieldBeamFanSpell.h"
#include "@FireballimpactParticles.h"
#include "@MeleeFollower.h"
#include "@RangedFollower.h"
#include "@Skele.h"
/******************************************************************************/
// CPP
/******************************************************************************/
#include "Auto.h"
#include "Source/Characters/Base/Enemy.h"
#include "Source/Characters/Base/Follower.h"
#include "Source/Characters/Wizard/Player.h"
#include "Source/Characters/Wizard/Spells/Base/BaseSpell.h"
#include "Source/Characters/Wizard/Spells/Base/ShieldBeamFanSpell.h"
#include "Source/GamePlay.h"
#include "Source/Guis/AudioMenu.h"
#include "Source/Guis/GeneralSettingsMenu.h"
#include "Source/Guis/GraphicsMenu.h"
#include "Source/Guis/Keybinds.h"
#include "Source/Guis/PauseMenu.h"
#include "Source/Guis/SettingsMenu.h"
#include "Source/InitLoad.h"
#include "Source/Interface/Decals/SelectionDecals.h"
#include "Source/Interface/GUI/SelectWheel.h"
#include "Source/MainMenu.h"
#include "Source/Managers/DebugManager.h"
#include "Source/Managers/DebugUIManager.h"
#include "Source/Managers/GeneralFunctions.h"
#include "Source/Managers/Globals.h"
#include "Source/Managers/GuiManager.h"
#include "Source/Managers/LevelManager.h"
#include "Source/Managers/LocManager.h"
#include "Source/Managers/PhysManager.h"
#include "Source/Managers/ProgressManager.h"
#include "Source/Managers/SpellManager.h"
#include "Source/Managers/VFXManager.h"
#include "Source/Triggers/EnemySpawnTrigger.h"
#include "Source/VFX/FireballImpactParticles.h"
/******************************************************************************/
// INLINE, TEMPLATES
/******************************************************************************/
/******************************************************************************/
