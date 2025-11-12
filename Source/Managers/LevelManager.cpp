/******************************************************************************/
#include "stdafx.h"
/******************************************************************************/
Game::ObjMap<MainTower>          mainTowerCont; // container for the main tower

Game::ObjMap<Player>             playerCont;
Game::ObjMap<ShieldPiece>        shieldPieceCont;

Game::ObjMap<RangedFollower>     rangedFollowerCont;
Game::ObjMap<MeleeFollower>      meleeFollowerCont;

Game::ObjMap<Orc>                orcMinionCont;
Game::ObjMap<RangedMinion>       rangedMinionCont;
Game::ObjMap<Skele>              skeleCont;
Game::ObjMap<Ghost>              ghostCont;
Game::ObjMap<Demon>              demonCont;

Game::ObjMap<EnemySpawnTrigger>  enemySpawnTriggerCont;
Game::ObjMap<EnemySpawner>       enemySpawnerCont;

Game::ObjMap<Game::ObjParticles>  particlesCont;
Game::ObjMap<Interactable>       interactableCont;
Game::ObjMap<InvisibleWall>      invisWallCont;
Game::ObjMap<FlickerFlameLight>  flickerFlameCont;
Game::ObjMap<Game::ObjLightPoint> pointLightsCont;
Game::ObjMap<LocalFog>           localFogCont;
Game::ObjMap<LavaBlock>          lavaCont;
Game::ObjMap<LevelChangeTrigger> lvlChangeCont;
//Game::ObjMap<BeamSpellParticles> beamSpellParticlesCont;

namespace LevelManager
{
   File SaveFile;  
}

bool LevelManager::LoadLevel()
{
   
   Game::World.activeRange(6);
   
   Game::World.setObjType(mainTowerCont,      OBJ_MAIN_TOWER);
   
   //Game.World.setObjType(wizardCont,         OBJ_WIZARD);
   Game::World.setObjType(playerCont,         OBJ_PLAYER);
   Game::World.setObjType(shieldPieceCont,    OBJ_SHIELD_PIECE);
   
   Game::World.setObjType(rangedFollowerCont, OBJ_RANGED_FOLLOWER);
   Game::World.setObjType(meleeFollowerCont,  OBJ_MELEE_FOLLOWER);
   //Game.World.setObjType(baseFollowerCont,   OBJ_BASE_FOLLOWER);
   
   //Game.World.setObjType(baseEnemyCont,      OBJ_BASE_ENEMY);
   //REPA(baseEnemyCont) baseEnemyCont[i].ctrl.actor.user(ptr(i));
   Game::World.setObjType(orcMinionCont,      OBJ_ORC);
   Game::World.setObjType(rangedMinionCont,   OBJ_RANGED_MINION);
   Game::World.setObjType(skeleCont,          OBJ_SKELE);
   Game::World.setObjType(ghostCont,          OBJ_GHOST);
   Game::World.setObjType(demonCont,          OBJ_DEMON);
   
   Game::World.setObjType(enemySpawnTriggerCont, OBJ_ENEMY_SPAWN_TRIGGER);
   Game::World.setObjType(enemySpawnerCont,      OBJ_ENEMY_SPAWNER);
   
   Game::World.setObjType(particlesCont,            OBJ_PARTICLES);
   Game::World.setObjType(interactableCont,         OBJ_INTERACTABLE);
   Game::World.setObjType(invisWallCont,            OBJ_WALL_INVIS);
   Game::World.setObjType(flickerFlameCont,         OBJ_FLICKER_FLAME);
   Game::World.setObjType(pointLightsCont,          OBJ_POINT_LIGHT);
   Game::World.setObjType(localFogCont,             OBJ_LOCAL_FOG);
   Game::World.setObjType(lavaCont,                 OBJ_LAVA);   
   Game::World.setObjType(lvlChangeCont,            OBJ_LEVEL_CHANGE);
   //Game.World.setObjType(beamSpellParticlesCont,   OBJ_BEAM_PARTICLES);
   
   // world creation
   Game::World.mode(Game::WORLD_MODE::WORLD_FULL);
   Game::World.New(UID(1614166911, 1324120701, 198595492, 2480651221));
   if(Game::World.settings().environment)Game::World.settings().environment->set();
   
   return true;
}

void LevelManager::Update()
{
   Game::World.update(ActiveCam.at);
}

void LevelManager::Save()
{
   Game::World.save(SaveFile.writeMem());
} 

void LevelManager::Load()
{
   SaveFile.pos(0);
   Game::World.load(SaveFile);
}

/******************************************************************************/

Playlist lvl1, lvl2, lvl3, lvl4;

lvl level = one;

void AudioInit()
{
   lvl1+=UID(2851979787, 1305402866, 11260547, 3579556958);
   lvl2+=UID(28701050, 1301298402, 2195663015, 194762580);
   lvl3+=UID(812501336, 1261604765, 3077529478, 2845040970);
   lvl4+=UID(1748943586, 1253557292, 3982769329, 3487981207);
}

void AudioPlay()
{
   switch(level)
   {
      case one:   Music.play(lvl1); break;
      case two:   Music.play(lvl2); break;
      case three: Music.play(lvl3); break;
      case four:  Music.play(lvl4); break;
   }
}

/******************************************************************************/
