/******************************************************************************/
#include "stdafx.h"
/******************************************************************************/
State GamePlay(GameUpdate, GameDraw, GameInit, GameShut);

bool GameInit()
{
   Physics.create();
   
   LevelManager::LoadLevel();
   camManager.Init();
   DebugUI::CreateDebugUI();
   EnemyManager::Init();
   GuiManager::LoadGameGui();
   GuiManager::LoadElem();
   Keys::SetDefaults();
   //GuiManager::Load();
   
   AudioInit();
   
   Physics.ignore(PROJ_AG, PROJ_AG, true);
   
   return true;
}

bool GameUpdate()
{
   AudioPlay();
   if(GamePlayNS::state == PAUSE)
   {
      if(Keys::Press(Keys::PAUSE) && !settingsMenu.open)
      {
         GamePlayNS::Unpause();
      }
   }
   else
   {
      
      if(Keys::Press(Keys::PAUSE) && !settingsMenu.open)
      {
         GamePlayNS::Pause();
      }
      
      Physics.startSimulation().stopSimulation();
      
      // level
      LevelManager::Update(); // if no dialog window on screen
      EnemyManager::Update();
      VFXManager  ::Update();
      Water        .update(Vec2(1, 1));
      
      // camera 
      camManager.Update();
      
      // graphics
      GraphicsMenu::UpdateParams();
      
      SpellManager::Update();
   }
   
   // Interface
   GuiManager::Update();
   
   if(GamePlayNS::state == QUIT) return false;
   else return true;
}

void GameRender()
{
   VFXManager::Draw();
   
   Game::World.draw();
}

void GameDraw()
{
   //D.clearCol();

   // world
   Renderer(GameRender);
   //Physics.draw();
   
   // spells
   SpellManager::Draw();
    
   
   if(playerCont.elms()) playerCont[0].Draw();
   // ui
   Gui.draw();
}

void GameShut()
{
   //Keys::SaveToFile();
   Game::World.del();
   GuiManager::Unload();
}

/******************************************************************************/

namespace GamePlayNS
{
   GAMEPLAY_STATE state = RUNNING;
   
   void Pause()
   {
      Time.speed(0);
      state = PAUSE;
      GuiManager::Pause();      
   }
   
   void Unpause()
   {
      Time.speed(1);
      state = RUNNING;
      GuiManager::Unpause();
   }
}

/******************************************************************************/
