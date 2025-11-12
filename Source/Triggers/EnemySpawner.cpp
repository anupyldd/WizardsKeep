/******************************************************************************/
#include "stdafx.h"
/******************************************************************************/

EnemySpawner::EnemySpawner() : spawnEnemyType( NoEnemyType), spawnerID( -1), enemyPtr( null), enemySpawned( false)
{
   
}

EnemySpawner::~EnemySpawner()
{
   
}

void EnemySpawner::create(Object& obj)
{
   super::create(obj);   

   if(Param *par = obj.findParam("SpawnEnemyType"))   spawnEnemyType = par->asEnum(ENEMY_TYPE::NoEnemyType);
   if(Param *par = obj.findParam("SpawnerID"))        spawnerID      = par->asInt();
   
   
   switch(spawnEnemyType)
   {
      case NoEnemyType:
      break;
      
      case MeleeMinionType:
         enemyPtr = UID(119323847, 1277058485, 415131286, 533397080);
      break;
      
      case RangedMinionType:
         enemyPtr = UID(1970130163, 1313433527, 1703094417, 2168967619);
      break;
   }
}

bool EnemySpawner::update()
{
   if(enemySpawned) return false;
   return super::update();
}

void EnemySpawner::SpawnEnemy()
{
   if(enemyPtr == null) return;
   
   Vec sp = pos();
   sp.y = Game::World.hmHeight(Vec2(sp.x, sp.z));
   
   Game::World.objCreate(*enemyPtr, Matrix(enemyPtr->scale3(), sp));
   
   enemySpawned = true;
}

/******************************************************************************/
