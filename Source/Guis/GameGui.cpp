/******************************************************************************/
#include "stdafx.h"
/******************************************************************************/


GameGui gameGui;
/******************************************************************************/
   void GameGui::Init()
   {
      
      if(gameGuis.load(UID(1784493864, 1150064268, 1606375855, 2592466338)))
      {
         healthBar      = &gameGuis.getProgress("HealthBar");
         Gui += gameGuis;
         gameGuis.hide();
      }
   }
   void GameGui::SetKeyText()
   {
      waterKey ->text = Keys::FindKey((Keys::CK_WATER  .kb == KB_NONE) ? Ms.buttonName(Keys::CK_WATER  .ms) : Kb.keyName(Keys::CK_WATER .kb)).tag;
      fireKey  ->text = Keys::FindKey((Keys::CK_FIRE   .kb == KB_NONE) ? Ms.buttonName(Keys::CK_FIRE   .ms) : Kb.keyName(Keys::CK_FIRE  .kb)).tag;
      groundKey->text = Keys::FindKey((Keys::CK_GROUND .kb == KB_NONE) ? Ms.buttonName(Keys::CK_GROUND .ms) : Kb.keyName(Keys::CK_GROUND.kb)).tag;
      energyKey->text = Keys::FindKey((Keys::CK_ENERGY .kb == KB_NONE) ? Ms.buttonName(Keys::CK_ENERGY .ms) : Kb.keyName(Keys::CK_ENERGY.kb)).tag;
      beamKey  ->text = Keys::FindKey((Keys::CK_BEAM   .kb == KB_NONE) ? Ms.buttonName(Keys::CK_BEAM   .ms) : Kb.keyName(Keys::CK_BEAM  .kb)).tag;
      shieldKey->text = Keys::FindKey((Keys::CK_SHIELD .kb == KB_NONE) ? Ms.buttonName(Keys::CK_SHIELD .ms) : Kb.keyName(Keys::CK_SHIELD.kb)).tag;
      spreadKey->text = Keys::FindKey((Keys::CK_SPREAD .kb == KB_NONE) ? Ms.buttonName(Keys::CK_SPREAD .ms) : Kb.keyName(Keys::CK_SPREAD.kb)).tag;
   }
   void GameGui::Open()
   {
      gameGuis.show();
      open = true;
   }
   void GameGui::Close()
   {
      gameGuis.hide();
      open = false;
   }
   void GameGui::ToggleHints()
   {
      if(waterKey->hidden()) 
      {
         waterKey ->show();
         fireKey  ->show();
         groundKey->show();
         energyKey->show();
         beamKey  ->show();
         shieldKey->show();
         spreadKey->show();
      }
      else
      {
         waterKey ->hide();
         fireKey  ->hide();
         groundKey->hide();
         energyKey->hide();
         beamKey  ->hide();
         shieldKey->hide();
         spreadKey->hide();
      }
   }
   void GameGui::Update()
   {
      if(!open) return;
      if(!player)
      {
         player = &playerCont[0];
      }
      
      if(updTimer <= 0)
      {
         updTimer = updTimerRef;
         
         UpdateHealthBar();
      }
      else
      {
         updTimer -= Time.d(); 
      }
   }
   void GameGui::UpdateHealthBar()
   {
      healthBar->set(player->health, player->healthRef);
   }
GameGui::GameGui() : open( false), updTimer( 0.05f), updTimerRef( 0.05f), player( null), waterIcon( null), fireIcon( null), groundIcon( null), energyIcon( null), beamIcon( null), shieldIcon( null), spreadIcon( null), healthBar( null), waterBar( null), fireBar( null), groundBar( null), energyBar( null), beamBar( null), shieldBar( null), spreadBar( null), waterKey( null), fireKey( null), groundKey( null), energyKey( null), beamKey( null), shieldKey( null), spreadKey( null) {}

/******************************************************************************/
