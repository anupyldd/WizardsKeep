/******************************************************************************/
#include "stdafx.h"
/******************************************************************************/

/******************************************************************************/
   void LevelChangeTrigger::create(Object& obj)
   {
      super::create(obj);
      
      if(Param *par=obj.findParam("Next" )) next =par->asText();
      actor.collision(false);
      
   }
   bool LevelChangeTrigger::update()
   {
      if(part)
      {
         ObjectPtr v = UID(1470552147, 1204465573, 3527103391, 2199245435);
         Game::World.objCreate(*v, matrixScaled());
         part = false;
      }
      
      if(actor.cuts(IndexToFlag(PLAYER_AG)))
      {
         SwitchLevel();
         LogConsole(true); Log(S+"SWITCHED LEVEL");
      }
      
      return super::update();
   }
   void LevelChangeTrigger::Activate()
   {
      active = true;
      part = true;
      actor.collision(true);
   }
   void LevelChangeTrigger::SwitchLevel()
   {
      if(next == "FOREST")
      {
         Game::World.New(UID(1614166911, 1324120701, 198595492, 2480651221));
         if(Game::World.settings().environment)Game::World.settings().environment->set();
      }
      else if(next == "PINE")
      {
         Game::World.New(UID(3673727608, 1329918610, 240855204, 2357457113));
         if(Game::World.settings().environment)Game::World.settings().environment->set();
         level=two;
      }
      else if(next == "ROCK")
      {
         Game::World.New(UID(2955449397, 1199277941, 1091930797, 3702270078));
         if(Game::World.settings().environment)Game::World.settings().environment->set();
         level=three;
      }  
      else if(next == "CAVE")
      {
         Game::World.New(UID(928399076, 1269983566, 73003181, 1889521127));
         if(Game::World.settings().environment)Game::World.settings().environment->set();
         level=four;
      }
   }
LevelChangeTrigger::LevelChangeTrigger() : active( false), part( true) {}

/******************************************************************************/
