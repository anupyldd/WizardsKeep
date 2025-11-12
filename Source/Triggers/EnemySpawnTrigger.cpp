/******************************************************************************/
#include "stdafx.h"
/******************************************************************************/
void EnemySpawnTriggerReport(ActorInfo &trigger, ActorInfo &actor, PHYS_CONTACT contact)
{
   
   if(actor.group == PLAYER_AG)
   {
      EnemySpawnTrigger* enemyTrigger = (EnemySpawnTrigger*) trigger.obj;
      
      if(!enemyTrigger->isTriggered)
      {
         enemyTrigger->isTriggered = true;
         LogConsole(true);
         Log(S+"Triggered enemy spawn trigger. ID range "+
               enemyTrigger->beginID+" - "+enemyTrigger->endID+'\n');
      }
      
   }
}

// definitions

EnemySpawnTrigger::EnemySpawnTrigger()
   :
   isTriggered(false), baseEnemyNum( 0), beginID( -1), endID( -1)
{
   
}

EnemySpawnTrigger::~EnemySpawnTrigger()
{
   
}

void EnemySpawnTrigger::create(Object& obj)
{
   super::create(obj);
   
   // get enemy nums
   if(Param *par = obj.findParam("BaseEnemyNum"))  baseEnemyNum   = par->asInt();
   if(Param *par = obj.findParam("BeginID"))       beginID        = par->asInt();
   if(Param *par = obj.findParam("EndID"))         endID          = par->asInt();
   
   actor.trigger(true);
   actor.group(ENEMY_SPAWNER_TRIGGER_AG);
   actor.ccd(false);
}

bool EnemySpawnTrigger::update()
{
   if(actor.is()) Physics.reportTrigger(Global::TriggerReport);
   
   if(isTriggered)
   {
      SpawnEnemies();
      
      return false;
   }
   return super::update();
}

void EnemySpawnTrigger::SpawnEnemies()
{
   
   REPA(enemySpawnerCont)
   {
      if((uintptr)enemySpawnerCont[i].spawnerID >= beginID && 
         (uintptr)enemySpawnerCont[i].spawnerID <= endID)
      {
         LogConsole(true);
         Log(S+"Activated enemy spawner with ID "+enemySpawnerCont[i].spawnerID+'\n');
         
         enemySpawnerCont[i].SpawnEnemy();
      }
   }
   
   EnemyManager::inCombat = true;
   
}

bool EnemySpawnTrigger::TooClose(Vec& inPos)
{
   REPA(spawnPos)
   {
      if(Dist(inPos, spawnPos[i]) < 2) return true;
   }
   return false;
}

/******************************************************************************/
