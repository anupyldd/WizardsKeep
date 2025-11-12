/******************************************************************************/
#include "stdafx.h"
/******************************************************************************/
// MANAGES DEBUG UI

namespace DebugUI
{
   
   
   GuiObjs debugMenu;
   bool menuIsOpen = false;

   Button* physDrawToggle;
   Button* pathDrawToggle;

   void CreateDebugUI()
   {
      debugMenu.load(UID(1203010919, 1303845422, 511700878, 3720990392));
      physDrawToggle = &debugMenu.getButton("physDrawToggle");
      
      
   }
   
   void DrawUI()
   {
      if(Kb.bp(KB_TILDE))
      {
         if(!menuIsOpen) 
         {
            Gui += debugMenu;
            menuIsOpen = true;
         }
         else
         {
            Gui -= debugMenu;
            menuIsOpen = false;
         }
      }
      
   }
   
   void UpdateUI()
   {
      
   }
   

   
}


/******************************************************************************/
