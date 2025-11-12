/******************************************************************************/
#include "stdafx.h"
/******************************************************************************/
// manages main game gui

/******************************************************************************/

namespace GuiManager
{
   
   void Init()
   {
      //ckGui       .Init();
      LogConsole(true); Log(S+"Started loading gui'\n");
      
      elemGui     .Init();
      LogConsole(true); Log(S+"Loaded elem'\n");
      settingsMenu.Init();
      LogConsole(true); Log(S+"Loaded settings'\n");
      pauseMenu   .Init();
      LogConsole(true); Log(S+"Loaded pause'\n");
      //dialogBox   .Init();
   }
   
   void Update()
   {
      gameGui     .Update();
      elemGui     .Update();
      settingsMenu.Update();
      pauseMenu   .Update();
      Gui         .update();
   }
   
   void Unload()
   {
      
   }
   
   void LoadElem()
   {
      elemGui.Open();
   }
   
   void UnloadElem()
   {
      elemGui.Close();
   }
   
   void LoadGameGui()
   {
      gameGui.Init();
      gameGui.Open();
   }
   
   void UnloadGameGui()
   {
      gameGui.Close();
   }
   
   void Pause()
   {
      pauseMenu.Open();
      UnloadGameGui();
      UnloadElem();
   }
   
   void Unpause()
   {
      pauseMenu.Close();
      LoadGameGui();
      LoadElem();
   }
   
   void OpenSettings()
   {
      settingsMenu.Open();
   }
   
   void CloseSettings()
   {
      settingsMenu.Close();
   }
}

/******************************************************************************/
