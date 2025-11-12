/******************************************************************************/
#include "stdafx.h"
/******************************************************************************/


namespace SpellManager
{
   bool spellActive = false;  // true when beam is active
   
   Memc<int> spellIDs;        // for storing all IDs
   
/******************************************************************************/
   
   void RemoveWizardSpells()
   {
      REPA(playerSpellCont)
      {
         if(!playerSpellCont[i]->valid)
         {
            delete playerSpellCont[i];
            playerSpellCont.remove(i, true);
            
            LogConsole(true);
            Log(S + "Removed wizard spell on index " + i + '\n');
         }
      }
      
      playerCont[0].RemoveSpells();
   }
   
   void RemoveEnemySpells()
   {
      if(EnemyManager::inCombat)
      {
         int contSize = enemiesCont.elms();
         
         for(int i = 0; i < contSize; i++)
         {
            int projContSize = enemiesCont[i]->projCont.elms();
            for(int j = 0; j < projContSize; j++)
            {
               if(!enemiesCont[i]->projCont[j].isValid)
               {
                  enemiesCont[i]->projCont.remove(j, true);
               }
            }
         }
      }
   }
   
   void RemoveFollowerSpells()
   {
      int contSize = followerCont.elms();
      
      for(int i = 0; i < contSize; i++)
      {
         int projContSize = followerCont[i]->projCont.elms();
         for(int j = 0; j < projContSize; j++)
         {
            if(!followerCont[i]->projCont[j].isValid)
            {
               followerCont[i]->projCont.remove(j, true);
            }
         }
      }
   }
   
/******************************************************************************/
   
   void UpdateWizardSpells()
   {      
      REPA(playerSpellCont)
      {
         if(playerSpellCont[i]->valid) playerSpellCont[i]->Update();
      }
   }
   
/******************************************************************************/
   
   void UpdateEnemySpells()
   {
      int contSize = enemiesCont.elms();
      
      for(int i = 0; i < contSize; i++)
      {
         int projContSize = enemiesCont[i]->projCont.elms();
         for(int j = 0; j < projContSize; j++)
         {
            enemiesCont[i]->projCont.addr(j)->Update();
         }
      }
   }
   
/******************************************************************************/
   
   void UpdateFollowerSpells()
   {
      int contSize = followerCont.elms();
      
      for(int i = 0; i < contSize; i++)
      {
         int projContSize = followerCont[i]->projCont.elms();
         for(int j = 0; j < projContSize; j++)
         {
            followerCont[i]->projCont.addr(j)->Update();
         }
      }
      
   }
   
/******************************************************************************/

}


/******************************************************************************/
