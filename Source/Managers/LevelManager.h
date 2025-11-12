/******************************************************************************/
extern Game::ObjMap<MainTower>          mainTowerCont;
extern Game::ObjMap<Player>             playerCont;
extern Game::ObjMap<ShieldPiece>        shieldPieceCont;
extern Game::ObjMap<RangedFollower>     rangedFollowerCont;
extern Game::ObjMap<MeleeFollower>      meleeFollowerCont;
extern Game::ObjMap<Orc>                orcMinionCont;
extern Game::ObjMap<RangedMinion>       rangedMinionCont;
extern Game::ObjMap<Skele>              skeleCont;
extern Game::ObjMap<Ghost>              ghostCont;
extern Game::ObjMap<Demon>              demonCont;
extern Game::ObjMap<EnemySpawnTrigger>  enemySpawnTriggerCont;
extern Game::ObjMap<EnemySpawner>       enemySpawnerCont;
extern Game::ObjMap<Game::ObjParticles>  particlesCont;
extern Game::ObjMap<Interactable>       interactableCont;
extern Game::ObjMap<InvisibleWall>      invisWallCont;
extern Game::ObjMap<FlickerFlameLight>  flickerFlameCont;
extern Game::ObjMap<Game::ObjLightPoint> pointLightsCont;
extern Game::ObjMap<LocalFog>           localFogCont;
extern Game::ObjMap<LavaBlock>          lavaCont;
extern Game::ObjMap<LevelChangeTrigger> lvlChangeCont;
namespace LevelManager
{
   extern File SaveFile;
} // namespace LevelManager
extern Playlist lvl1, lvl2, lvl3, lvl4;
extern lvl level ;
/******************************************************************************/
namespace LevelManager
{
   bool LoadLevel();
   void Update();
   void Save();
   void Load();
bool LevelManager::LoadLevel();
void LevelManager::Update();
void LevelManager::Save();
void LevelManager::Load();
} // namespace LevelManager
void AudioInit();
void AudioPlay();
/******************************************************************************/
