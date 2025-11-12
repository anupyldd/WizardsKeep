/******************************************************************************/
#include "stdafx.h"
/******************************************************************************/


void CloseSettingsMenuBtnFunc(ptr)
{
   settingsMenu.Close();
}

SettingsMenu settingsMenu; // settings menu object

/******************************************************************************/
/**Rebind functions************************************************************/
/******************************************************************************/

void Rebind(ptr)
{
   settingsMenu.btnPressed = (Button*) Gui.msLit();
   settingsMenu.Waiting();
   LogConsole(true); Log(S+"Pressed "+settingsMenu.btnPressed->desc());
   
   //if(desc == "PAUSE") settingsMenu.keyToBind = 
}

void ResetKeybinds(ptr)
{
   Keys::ResetToDefault();
   settingsMenu.SetBtnText();
}

/******************************************************************************/



/******************************************************************************/
   void SettingsMenu::Init()
   {
      
      
      GraphicsMenu::Init();
      LogConsole(true); Log(S+"Loaded graphics menu'\n");
      GeneralSettingsMenu::Init();
      LogConsole(true); Log(S+"Loaded general settings menu'\n");
      AudioMenu::Init();
      LogConsole(true); Log(S+"Loaded audio menu'\n");
      
      if(guis.load(UID(1253419982, 1080761554, 604246938, 2241740600)))
      {
         mainRegion                 = &guis.getRegion("MainRegion");
         
         settingsTitleText          = &guis.getText("SettingsTitle");
         
         tabs                       = &guis.getTabs("SettingsTabs");
         tabs->set(0);
         
         tabs->tab(0) += *GraphicsMenu::graphicsRegion;
         GraphicsMenu::graphicsRegion->pos(Vec2(0, -0.3f));
         GraphicsMenu::graphicsRegion->scrollToY(0);
         
         tabs->tab(3) += *GeneralSettingsMenu::region;
         GeneralSettingsMenu::region->pos(Vec2(0, -0.3f));
         GeneralSettingsMenu::region->scrollToY(0);
         
         tabs->tab(1) += *AudioMenu::region;
         AudioMenu::region->pos(Vec2(0, -0.3f));
         AudioMenu::region->scrollToY(0);
         
         closeBtn                   = &guis.getButton("CloseBtn");
         closeBtn->func(CloseSettingsMenuBtnFunc);
         
         Gui += guis;
         guis.hide();
      }   
         /******************************************************************************/
      if(keybindsGuis.load(UID(3877098837, 1200838686, 4202017180, 1395382449)))
      {
         keybindsRegion             = &keybindsGuis.getRegion("KeybindsRegion");
         
         
         keysGenText                = &keybindsGuis.getText("GeneralKeysTitle");  // keysGenText             .text = Loc::FindInterfaceNode("KEYS_TITLE_GENERAL")     .text;
         keysCtrl1Text              = &keybindsGuis.getText("CtrlScheme1Text");    //keysCtrl1Text           .text = Loc::FindInterfaceNode("KEYS_TITLE_CTRL1")       .text;
         keysCtrl2Text              = &keybindsGuis.getText("CtrlScheme2Text");   // keysCtrl2Text           .text = Loc::FindInterfaceNode("KEYS_TITLE_CTRL2")       .text;
         
         keysGenPauseText           = &keybindsGuis.getText("PauseText");         // keysGenPauseText        .text = Loc::FindInterfaceNode("KEYS_GENERAL_PAUSE")     .text;
                                                                                  //
         keysCtrl1MoveText          = &keybindsGuis.getText("Move1Text");         // keysCtrl1MoveText       .text = Loc::FindInterfaceNode("KEYS_CTRL1_MOVE")        .text;
         keysCtrl1AttackText        = &keybindsGuis.getText("Attack1Text");       // keysCtrl1AttackText     .text = Loc::FindInterfaceNode("KEYS_CTRL1_ATTACK")      .text;                                                                                         
         keysCtrl1CamRotText        = &keybindsGuis.getText("RotCam1Text");       // keysCtrl1CamRotText     .text = Loc::FindInterfaceNode("KEYS_CTRL1_CAMROT")      .text;
         keysCtrl1InteractText      = &keybindsGuis.getText("Interact1Text");      //keysCtrl1InteractText   .text = Loc::FindInterfaceNode("KEYS_CTRL1_INTERACT")    .text;
         keysCtrl1WaterText         = &keybindsGuis.getText("Water1Text");        // keysCtrl1WaterText      .text = Loc::FindInterfaceNode("KEYS_CTRL1_WATER")       .text;
         keysCtrl1FireText          = &keybindsGuis.getText("Fire1Text");          //keysCtrl1FireText       .text = Loc::FindInterfaceNode("KEYS_CTRL1_FIRE")        .text;
         keysCtrl1GroundText        = &keybindsGuis.getText("Ground1Text");        //keysCtrl1GroundText     .text = Loc::FindInterfaceNode("KEYS_CTRL1_GROUND")      .text;
         keysCtrl1EnergyText        = &keybindsGuis.getText("Energy1Text");        //keysCtrl1EnergyText     .text = Loc::FindInterfaceNode("KEYS_CTRL1_ENERGY")      .text;
         keysCtrl1BeamText          = &keybindsGuis.getText("Beam1Text");          //keysCtrl1BeamText       .text = Loc::FindInterfaceNode("KEYS_CTRL1_BEAM")        .text;
         keysCtrl1ShieldText        = &keybindsGuis.getText("Shield1Text");        //keysCtrl1ShieldText     .text = Loc::FindInterfaceNode("KEYS_CTRL1_SHIELD")      .text;
         keysCtrl1SpreadText        = &keybindsGuis.getText("Spread1Text");        //keysCtrl1SpreadText     .text = Loc::FindInterfaceNode("KEYS_CTRL1_SPREAD")      .text;
         
         keysCtrl2MoveUpText        = &keybindsGuis.getText("MoveUp2Text");        //keysCtrl2MoveUpText     .text = Loc::FindInterfaceNode("KEYS_CTRL2_MOVE_UP")     .text;
         keysCtrl2MoveDownText      = &keybindsGuis.getText("MoveDown2Text");      //keysCtrl2MoveDownText   .text = Loc::FindInterfaceNode("KEYS_CTRL2_MOVE_DOWN")   .text;
         keysCtrl2MoveLeftText      = &keybindsGuis.getText("MoveLeft2Text");      //keysCtrl2MoveLeftText   .text = Loc::FindInterfaceNode("KEYS_CTRL2_MOVE_LEFT")   .text;
         keysCtrl2MoveRightText     = &keybindsGuis.getText("MoveRight2Text");     //keysCtrl2MoveRightText  .text = Loc::FindInterfaceNode("KEYS_CTRL2_MOVE_RIGHT")  .text; 
         keysCtrl2WheelText         = &keybindsGuis.getText("ElemWheel2Text");     //keysCtrl2WheelText      .text = Loc::FindInterfaceNode("KEYS_CTRL2_WHEEL")       .text;
         keysCtrl2CamRotText        = &keybindsGuis.getText("CamRot2Text");        //keysCtrl2CamRotText     .text = Loc::FindInterfaceNode("KEYS_CTRL2_CAMROT")      .text;
         keysCtrl2InteractText      = &keybindsGuis.getText("Interact2Text");      //keysCtrl2InteractText   .text = Loc::FindInterfaceNode("KEYS_CTRL2_INTERACT")    .text; 
         keysCtrl2RunText           = &keybindsGuis.getText("Run2Text");           //keysCtrl2RunText        .text = Loc::FindInterfaceNode("KEYS_CTRL2_SPRINT")         .text; 
         
         /******************************************************************************/
         
         resetBtn                   = &keybindsGuis.getButton("ResetBtn");        // resetBtn                .text = Loc::FindInterfaceNode("RESET_TO_DEFAULT")       .text;
         resetBtn->func(ResetKeybinds);
         
         keysGenPauseBtn            = &keybindsGuis.getButton("GenPauseBtn");     // keysGenPauseBtn         .text = Keys::FindKey((Keys::PAUSE.kb == KB_NONE)        ? Ms.buttonName(Keys::PAUSE.ms)        : Kb.keyName(Keys::PAUSE.kb)).tag;            
         keysGenPauseBtn->func(Rebind).user = &Keys::PAUSE;   //ptr(&desc[0]);     //.user = &desc[0]; 
                                                                                  //
         keysCtrl1MoveBtn           = &keybindsGuis.getButton("Move1Btn");         //keysCtrl1MoveBtn        .text = Keys::FindKey((Keys::CK_MOVE.kb == KB_NONE)      ? Ms.buttonName(Keys::CK_MOVE.ms)      : Kb.keyName(Keys::CK_MOVE.kb)).tag;            
            keysCtrl1MoveBtn->func(Rebind).user = &Keys::CK_MOVE;
         keysCtrl1AttackBtn         = &keybindsGuis.getButton("Attack1Btn");  //     keysCtrl1AttackBtn      .text = Keys::FindKey((Keys::CK_ATTACK.kb == KB_NONE)    ? Ms.buttonName(Keys::CK_ATTACK.ms)    : Kb.keyName(Keys::CK_ATTACK.kb)).tag;            
            keysCtrl1AttackBtn->func(Rebind).user = &Keys::CK_ATTACK;
         keysCtrl1CamRotBtn         = &keybindsGuis.getButton("CamRot1Btn");    //   keysCtrl1CamRotBtn      .text = Keys::FindKey((Keys::CK_CAM_ROT.kb == KB_NONE)   ? Ms.buttonName(Keys::CK_CAM_ROT.ms)   : Kb.keyName(Keys::CK_CAM_ROT.kb)).tag;            
            keysCtrl1CamRotBtn->func(Rebind).user = &Keys::CK_CAM_ROT;
         keysCtrl1InteractBtn       = &keybindsGuis.getButton("Interact1Btn");    // keysCtrl1InteractBtn    .text = Keys::FindKey((Keys::CK_INTERACT.kb == KB_NONE)  ? Ms.buttonName(Keys::CK_INTERACT.ms)  : Kb.keyName(Keys::CK_INTERACT.kb)).tag;            
            keysCtrl1InteractBtn->func(Rebind).user = &Keys::CK_INTERACT;
         keysCtrl1WaterBtn          = &keybindsGuis.getButton("Water1Btn");        //keysCtrl1WaterBtn       .text = Keys::FindKey((Keys::CK_WATER.kb == KB_NONE)     ? Ms.buttonName(Keys::CK_WATER.ms)     : Kb.keyName(Keys::CK_WATER.kb)).tag;            
            keysCtrl1WaterBtn->func(Rebind).user = &Keys::CK_WATER;
         keysCtrl1FireBtn           = &keybindsGuis.getButton("Fire1Btn"); //        keysCtrl1FireBtn        .text = Keys::FindKey((Keys::CK_FIRE.kb == KB_NONE)      ? Ms.buttonName(Keys::CK_FIRE.ms)      : Kb.keyName(Keys::CK_FIRE.kb)).tag;            
            keysCtrl1FireBtn->func(Rebind).user = &Keys::CK_FIRE;             //
         keysCtrl1GroundBtn         = &keybindsGuis.getButton("Ground1Btn"); //      keysCtrl1GroundBtn      .text = Keys::FindKey((Keys::CK_GROUND.kb == KB_NONE)    ? Ms.buttonName(Keys::CK_GROUND.ms)    : Kb.keyName(Keys::CK_GROUND.kb)).tag;            
            keysCtrl1GroundBtn->func(Rebind).user = &Keys::CK_GROUND;
         keysCtrl1EnergyBtn         = &keybindsGuis.getButton("Energy1Btn");   //    keysCtrl1EnergyBtn      .text = Keys::FindKey((Keys::CK_ENERGY.kb == KB_NONE)    ? Ms.buttonName(Keys::CK_ENERGY.ms)    : Kb.keyName(Keys::CK_ENERGY.kb)).tag;            
            keysCtrl1EnergyBtn->func(Rebind).user = &Keys::CK_ENERGY;
         keysCtrl1BeamBtn           = &keybindsGuis.getButton("Beam1Btn");       //  keysCtrl1BeamBtn        .text = Keys::FindKey((Keys::CK_BEAM.kb == KB_NONE)      ? Ms.buttonName(Keys::CK_BEAM.ms)      : Kb.keyName(Keys::CK_BEAM.kb)).tag;            
            keysCtrl1BeamBtn->func(Rebind).user = &Keys::CK_BEAM;
         keysCtrl1ShieldBtn         = &keybindsGuis.getButton("Shield1Btn");       //keysCtrl1ShieldBtn      .text = Keys::FindKey((Keys::CK_SHIELD.kb == KB_NONE)    ? Ms.buttonName(Keys::CK_SHIELD.ms)    : Kb.keyName(Keys::CK_SHIELD.kb)).tag;            
            keysCtrl1ShieldBtn->func(Rebind).user = &Keys::CK_SHIELD;
         keysCtrl1SpreadBtn         = &keybindsGuis.getButton("Spread1Btn");       //keysCtrl1SpreadBtn      .text = Keys::FindKey((Keys::CK_SPREAD.kb == KB_NONE)    ? Ms.buttonName(Keys::CK_SPREAD.ms)    : Kb.keyName(Keys::CK_SPREAD.kb)).tag;            
            keysCtrl1SpreadBtn->func(Rebind).user = &Keys::CK_SPREAD;
         
         
         keysCtrl2MoveUpBtn         = &keybindsGuis.getButton("MoveUp2Btn");  //     keysCtrl2MoveUpBtn      .text = Keys::FindKey((Keys::TS_UP.kb == KB_NONE)        ? Ms.buttonName(Keys::TS_UP.ms)        : Kb.keyName(Keys::TS_UP.kb)).tag;            
            keysCtrl2MoveUpBtn->func(Rebind).user = &Keys::TS_UP;
         keysCtrl2MoveDownBtn       = &keybindsGuis.getButton("MoveDown2Btn");//     keysCtrl2MoveDownBtn    .text = Keys::FindKey((Keys::TS_DOWN.kb == KB_NONE)      ? Ms.buttonName(Keys::TS_DOWN.ms)      : Kb.keyName(Keys::TS_DOWN.kb)).tag;            
            keysCtrl2MoveDownBtn->func(Rebind).user = &Keys::TS_DOWN;
         keysCtrl2MoveLeftBtn       = &keybindsGuis.getButton("MoveLeft2Btn");  //   keysCtrl2MoveLeftBtn    .text = Keys::FindKey((Keys::TS_LEFT.kb == KB_NONE)      ? Ms.buttonName(Keys::TS_LEFT.ms)      : Kb.keyName(Keys::TS_LEFT.kb)).tag;            
            keysCtrl2MoveLeftBtn->func(Rebind).user = &Keys::TS_LEFT;
         keysCtrl2MoveRightBtn      = &keybindsGuis.getButton("MoveRight2Btn");   // keysCtrl2MoveRightBtn   .text = Keys::FindKey((Keys::TS_RIGHT.kb == KB_NONE)     ? Ms.buttonName(Keys::TS_RIGHT.ms)     : Kb.keyName(Keys::TS_RIGHT.kb)).tag;            
            keysCtrl2MoveRightBtn->func(Rebind).user = &Keys::TS_RIGHT;
         keysCtrl2AttackBtn         = &keybindsGuis.getButton("Attack2Btn");       //keysCtrl2AttackBtn      .text = Keys::FindKey((Keys::TS_ATTACK.kb == KB_NONE)    ? Ms.buttonName(Keys::TS_ATTACK.ms)    : Kb.keyName(Keys::TS_ATTACK.kb)).tag;            
            keysCtrl2AttackBtn->func(Rebind).user = &Keys::TS_ATTACK;
         keysCtrl2WheelBtn          = &keybindsGuis.getButton("ElementWheel2Btn"); //keysCtrl2WheelBtn       .text = Keys::FindKey((Keys::TS_WHEEL.kb == KB_NONE)     ? Ms.buttonName(Keys::TS_WHEEL.ms)     : Kb.keyName(Keys::TS_WHEEL.kb)).tag;            
            keysCtrl2WheelBtn->func(Rebind).user = &Keys::TS_WHEEL;
         keysCtrl2CamRotBtn         = &keybindsGuis.getButton("CamRot2Btn");       //keysCtrl2CamRotBtn      .text = Keys::FindKey((Keys::TS_CAM_ROT.kb == KB_NONE)   ? Ms.buttonName(Keys::TS_CAM_ROT.ms)   : Kb.keyName(Keys::TS_CAM_ROT.kb)).tag;            
            keysCtrl2CamRotBtn->func(Rebind).user = &Keys::TS_CAM_ROT;
         keysCtrl2InteractBtn       = &keybindsGuis.getButton("Interact2Btn");     //keysCtrl2InteractBtn    .text = Keys::FindKey((Keys::TS_INTERACT.kb == KB_NONE)  ? Ms.buttonName(Keys::TS_INTERACT.ms)  : Kb.keyName(Keys::TS_INTERACT.kb)).tag;            
            keysCtrl2InteractBtn->func(Rebind).user = &Keys::TS_INTERACT;
         keysCtrl2RunBtn            = &keybindsGuis.getButton("Run2Btn");         // keysCtrl2RunBtn         .text = Keys::FindKey((Keys::TS_RUN.kb == KB_NONE)       ? Ms.buttonName(Keys::TS_RUN.ms)       : Kb.keyName(Keys::TS_RUN.kb)).tag;            
            keysCtrl2RunBtn->func(Rebind).user = &Keys::TS_RUN;
            
         tabs->tab(2) += *keybindsRegion;
         keybindsRegion->pos(Vec2(0, -0.3f));
         keybindsRegion->scrollToY(0);
      }
      
      if(waitingGuis.load(UID(1652047385, 1279554780, 1270295207, 3955309196)))
      {
         waitingRegion             = &waitingGuis.getRegion("WaitingRegion");
         keysRebindPromptText      = &waitingGuis.getText  ("WaitingText"  );       // keysRebindPromptText.text = Loc::FindInterfaceNode("REBIND_PROMPT").text;
         
         tabs->tab(2) += *waitingRegion;
         waitingRegion->pos(Vec2(0, 0));
         waitingRegion->hide();
      }
      
      if(inUseGuis.load(UID(4140775184, 1147755959, 1980459401, 1363105606)))
      {
         inUseRegion              = &inUseGuis.getRegion("InUseRegion");
         keysAlreadyInUseText     = &inUseGuis.getText  ("InUseText"  );     //   keysAlreadyInUseText.text = Loc::FindInterfaceNode("KEY_ALREADY_IN_USE").text;
         
         tabs->tab(2) += *inUseRegion;
         inUseRegion->pos(Vec2(0, 0));
         inUseRegion->hide();
      }
   }
   void SettingsMenu::SetBtnText()
   {      
      keysGenPauseBtn         ->text = Keys::FindKey((Keys::PAUSE.kb == KB_NONE)        ? Ms.buttonName(Keys::PAUSE.ms)        : Kb.keyName(Keys::PAUSE.kb)).tag;            
      
      keysCtrl1MoveBtn        ->text = Keys::FindKey((Keys::CK_MOVE.kb == KB_NONE)      ? Ms.buttonName(Keys::CK_MOVE.ms)      : Kb.keyName(Keys::CK_MOVE.kb)).tag;            
      keysCtrl1AttackBtn      ->text = Keys::FindKey((Keys::CK_ATTACK.kb == KB_NONE)    ? Ms.buttonName(Keys::CK_ATTACK.ms)    : Kb.keyName(Keys::CK_ATTACK.kb)).tag;            
      keysCtrl1CamRotBtn      ->text = Keys::FindKey((Keys::CK_CAM_ROT.kb == KB_NONE)   ? Ms.buttonName(Keys::CK_CAM_ROT.ms)   : Kb.keyName(Keys::CK_CAM_ROT.kb)).tag;            
      keysCtrl1InteractBtn    ->text = Keys::FindKey((Keys::CK_INTERACT.kb == KB_NONE)  ? Ms.buttonName(Keys::CK_INTERACT.ms)  : Kb.keyName(Keys::CK_INTERACT.kb)).tag;            
      keysCtrl1WaterBtn       ->text = Keys::FindKey((Keys::CK_WATER.kb == KB_NONE)     ? Ms.buttonName(Keys::CK_WATER.ms)     : Kb.keyName(Keys::CK_WATER.kb)).tag;            
      keysCtrl1FireBtn        ->text = Keys::FindKey((Keys::CK_FIRE.kb == KB_NONE)      ? Ms.buttonName(Keys::CK_FIRE.ms)      : Kb.keyName(Keys::CK_FIRE.kb)).tag;            
      keysCtrl1GroundBtn      ->text = Keys::FindKey((Keys::CK_GROUND.kb == KB_NONE)    ? Ms.buttonName(Keys::CK_GROUND.ms)    : Kb.keyName(Keys::CK_GROUND.kb)).tag;            
      keysCtrl1EnergyBtn      ->text = Keys::FindKey((Keys::CK_ENERGY.kb == KB_NONE)    ? Ms.buttonName(Keys::CK_ENERGY.ms)    : Kb.keyName(Keys::CK_ENERGY.kb)).tag;            
      keysCtrl1BeamBtn        ->text = Keys::FindKey((Keys::CK_BEAM.kb == KB_NONE)      ? Ms.buttonName(Keys::CK_BEAM.ms)      : Kb.keyName(Keys::CK_BEAM.kb)).tag;            
      keysCtrl1ShieldBtn      ->text = Keys::FindKey((Keys::CK_SHIELD.kb == KB_NONE)    ? Ms.buttonName(Keys::CK_SHIELD.ms)    : Kb.keyName(Keys::CK_SHIELD.kb)).tag;            
      keysCtrl1SpreadBtn      ->text = Keys::FindKey((Keys::CK_SPREAD.kb == KB_NONE)    ? Ms.buttonName(Keys::CK_SPREAD.ms)    : Kb.keyName(Keys::CK_SPREAD.kb)).tag;            
      
      keysCtrl2MoveUpBtn      ->text = Keys::FindKey((Keys::TS_UP.kb == KB_NONE)        ? Ms.buttonName(Keys::TS_UP.ms)        : Kb.keyName(Keys::TS_UP.kb)).tag;            
      keysCtrl2MoveDownBtn    ->text = Keys::FindKey((Keys::TS_DOWN.kb == KB_NONE)      ? Ms.buttonName(Keys::TS_DOWN.ms)      : Kb.keyName(Keys::TS_DOWN.kb)).tag;            
      keysCtrl2MoveLeftBtn    ->text = Keys::FindKey((Keys::TS_LEFT.kb == KB_NONE)      ? Ms.buttonName(Keys::TS_LEFT.ms)      : Kb.keyName(Keys::TS_LEFT.kb)).tag;            
      keysCtrl2MoveRightBtn   ->text = Keys::FindKey((Keys::TS_RIGHT.kb == KB_NONE)     ? Ms.buttonName(Keys::TS_RIGHT.ms)     : Kb.keyName(Keys::TS_RIGHT.kb)).tag;            
      keysCtrl2AttackBtn      ->text = Keys::FindKey((Keys::TS_ATTACK.kb == KB_NONE)    ? Ms.buttonName(Keys::TS_ATTACK.ms)    : Kb.keyName(Keys::TS_ATTACK.kb)).tag;            
      keysCtrl2WheelBtn       ->text = Keys::FindKey((Keys::TS_WHEEL.kb == KB_NONE)     ? Ms.buttonName(Keys::TS_WHEEL.ms)     : Kb.keyName(Keys::TS_WHEEL.kb)).tag;            
      keysCtrl2CamRotBtn      ->text = Keys::FindKey((Keys::TS_CAM_ROT.kb == KB_NONE)   ? Ms.buttonName(Keys::TS_CAM_ROT.ms)   : Kb.keyName(Keys::TS_CAM_ROT.kb)).tag;            
      keysCtrl2InteractBtn    ->text = Keys::FindKey((Keys::TS_INTERACT.kb == KB_NONE)  ? Ms.buttonName(Keys::TS_INTERACT.ms)  : Kb.keyName(Keys::TS_INTERACT.kb)).tag;            
      keysCtrl2RunBtn         ->text = Keys::FindKey((Keys::TS_RUN.kb == KB_NONE)       ? Ms.buttonName(Keys::TS_RUN.ms)       : Kb.keyName(Keys::TS_RUN.kb)).tag;                
   }
   void SettingsMenu::Open()
   {
      guis.show();
      menuGui.hide();
      open = true;
      LogConsole(true); Log(S+"Opened Settings Menu\n");
      if(GamePlayNS::state == PAUSE) pauseMenu.Close();
   }
   void SettingsMenu::Close()
   {
      GraphicsMenu::SaveToFile();
      GeneralSettingsMenu::SaveToFile(); 
      AudioMenu::SaveToFile(); 
      guis.hide();
      menuGui.show();
      open = false;
      if(GamePlayNS::state == PAUSE) pauseMenu.Open();
   }
   void SettingsMenu::Waiting()
   {
      waitingGuis.show();
      waitingForKey = true;
      closeBtn->hide();
   }
   void SettingsMenu::StopWaiting()
   {
      waitingGuis.hide();
      waitingForKey = false;
      closeBtn->show();
   }
   void SettingsMenu::KeyInUse()
   {
      StopWaiting();
      inUseGuis.show();
      keyInUse = true;
      closeBtn->hide();
   }
   void SettingsMenu::HideKeyInUse()
   {
      inUseGuis.hide();
      keyInUse = false;
      closeBtn->show();
   }
   void SettingsMenu::Update()
   {
      if(!open) return;
      objUnderMs = Gui.msLit();
      //LogConsole(true); Log(S+"Updating...\n");
      
      if(keyInUse)
      {
         if(Kb.k.any() || MsAny())
         {
            HideKeyInUse();
            keyInUse = false;
            return;
         }
      }
      if(waitingForKey)
      {
         LogConsole(true); Log(S+"Waiting...\n");
         if(Kb.k.any())
         {
            Keys::Key* ktb = (Keys::Key*)btnPressed->user;
            Keys::Key k(Kb.k.k); 
            if(Keys::InUse(k))
            {
               keyInUse = true;
               waitingForKey = false;
               KeyInUse();
               LogConsole(true); Log(S+"Already in use\n");
               return; 
            }
            else
            {
               *ktb = k;
               StopWaiting();
               //SetBtnText();
               LogConsole(true); Log(S+"Set KB\n");
            }  
            StopWaiting();
         
         }
         else if(MsAny())
         {
            //Keys::Key* ktb = KeyToBind(btnPressed.desc());
            Keys::Key* ktb = (Keys::Key*)btnPressed->user;
            Keys::Key m(MsB());
            if(Keys::InUse(m))
            {
               keyInUse = true;
               waitingForKey = false;
               KeyInUse();
               LogConsole(true); Log(S+"Already in use\n");
               return;
            }
            else
            {
               *ktb = m;
               //SetBtnText();
               StopWaiting();
               SetBtnText();
               LogConsole(true); Log(S+"Set MS\n");
            }
            StopWaiting();
         }
      }
      
      Keys::UpdateKeysInUse();
      SetBtnText();
   }
   bool SettingsMenu::WaitingForKey()
   {
      return waitingForKey;
   }
   Keys::Key* SettingsMenu::KeyToBind(const Str& inDesc)
   {
           if(inDesc == "PAUSE")       return &Keys::PAUSE;
           
      else if(inDesc == "CK_MOVE")     return &Keys::CK_MOVE;
      else if(inDesc == "CK_ATTACK")   return &Keys::CK_ATTACK;
      else if(inDesc == "CK_CAM_ROT")  return &Keys::CK_CAM_ROT;
      else if(inDesc == "CK_INTERACT") return &Keys::CK_INTERACT;
      
      else if(inDesc == "CK_WATER")    return &Keys::CK_WATER;
      else if(inDesc == "CK_FIRE")     return &Keys::CK_FIRE;
      else if(inDesc == "CK_GROUND")   return &Keys::CK_GROUND;
      else if(inDesc == "CK_ENERGY")   return &Keys::CK_ENERGY;
      
      else if(inDesc == "CK_BEAM")     return &Keys::CK_BEAM;
      else if(inDesc == "CK_SHIELD")   return &Keys::CK_SHIELD;
      else if(inDesc == "CK_SPREAD")   return &Keys::CK_SPREAD;
      
      else if(inDesc == "TS_UP")       return &Keys::TS_UP;
      else if(inDesc == "TS_DOWN")     return &Keys::TS_DOWN;
      else if(inDesc == "TS_LEFT")     return &Keys::TS_LEFT;
      else if(inDesc == "TS_RIGHT")    return &Keys::TS_RIGHT;
      
      else if(inDesc == "TS_WHEEL")    return &Keys::TS_WHEEL;
      else if(inDesc == "TS_ATTACK")   return &Keys::TS_ATTACK;
      else if(inDesc == "TS_CAM_ROT")  return &Keys::TS_CAM_ROT;
      else if(inDesc == "TS_INTERACT") return &Keys::TS_INTERACT;
      else if(inDesc == "TS_RUN")      return &Keys::TS_RUN;
      
      else return null;
   }
   BtnDesc::BtnDesc(const Str& inDesc) : desc(inDesc) { }
SettingsMenu::SettingsMenu() : btnPressed( null), open( false), waitingForKey( false), keyInUse( false), objUnderMs( null) {}

BtnDesc::BtnDesc() : desc( "Default Desc") {}

/******************************************************************************/
