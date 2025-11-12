/******************************************************************************/
#include "stdafx.h"
/******************************************************************************/
namespace VFXManager
{
   void Draw()
   {
      // PLAYER
      REPA(playerCont[0].beamSpellCont)
      {   
         for(int j = 0; j < playerCont[0].beamSpellCont[i].beamCont.elms(); j++)
         {
            playerCont[0].beamSpellCont[i].beamCont[j].Draw();
         }
      }
      REPA(playerCont[0].shieldBeamFanCont)
      {   
         for(int j = 0; j < playerCont[0].shieldBeamFanCont[i].beamCont.elms(); j++)
         {
            playerCont[0].shieldBeamFanCont[i].beamCont[j].Draw();
         }
      }
      REPA(playerCont[0].projSpellCont)
      {   
         for(int j = 0; j < playerCont[0].projSpellCont[i].projCont.elms(); j++)
         {
            playerCont[0].projSpellCont[i].projCont[j].Draw();
         }
      }
      
      
      // OTHER
      REPA(fireballimpactPartCont)
      {
         fireballimpactPartCont[i].Draw();
      }
      
      REPA(interactableCont)
      {
         interactableCont[i].DrawOutline();
      }
      
      REPA(localFogCont)
      {
         localFogCont[i].Draw();
      }
      
      int size = ghostCont.elms();
      for(int i = 0; i < size; ++i)
      {
         int s = ghostCont[i].projCont.elms();
         for(int j = 0; j < s; ++j)
         {
            ghostCont[i].projCont[j].Draw();            
         }
      }
   }
   
/******************************************************************************/
   
   void Update()  // handles updates of vfx that is not a child of some other object
   {
      REPA(fireballimpactPartCont)
      {
         fireballimpactPartCont[i].Update();
         //LogConsole(true); Log(S+"Updating impact\n");
         
         if(fireballimpactPartCont[i].life < 0)
         {
            fireballimpactPartCont.remove(i, true);
            LogConsole(true); Log(S+"Deleted impact\n");
         }
         
      }
   }
}

/******************************************************************************/
