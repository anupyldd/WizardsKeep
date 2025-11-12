/******************************************************************************/
#include "stdafx.h"
/******************************************************************************/
namespace Global
{
   
   
   const int      OFFSETS[12] = {0, 30, 330, 60, 300, 90, 270, 120, 240, 150, 210, 180};  // spell offsets from center
   
         bool     HAS_FOLLOWERS = true; // later set to default false    // true when player has at least 1 follower
         
         
/******************************************************************************/
// Terrain material modifiers
/******************************************************************************/

   // speed mods
         

/******************************************************************************/
// Global trigger report function
/******************************************************************************/

   void TriggerReport(ActorInfo &trigger, ActorInfo &actor, PHYS_CONTACT contact)
   {
      switch(trigger.group)
      {
         case SHIELD_BEAM_TRIGGER_AG:
            if(actor.group == ENEMY_AG)
            {
               BaseCharacter* enemy = (BaseCharacter*) actor.obj;
               enemy->UpdateHealth(-10);
            }
         break;
         
         case ENEMY_SPAWNER_TRIGGER_AG:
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
         break;

         default:
            LogConsole(true);
            Log(S+"No trigger type selected"+'\n');
         break;
      }
   }
}

/******************************************************************************/
