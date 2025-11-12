/******************************************************************************/
#include "stdafx.h"
/******************************************************************************/

PauseMenu pauseMenu;

/******************************************************************************/

void ContinueBtnFunc(ptr)
{
   GamePlayNS::Unpause();
}

void PauseSettingsBtnFunc(ptr)
{
   GuiManager::OpenSettings();
}

void ToMenuBtnFunc(ptr)
{
   //MainMenu.set(1);
}

void QuitBtnFunc(ptr)
{
   GamePlayNS::state = QUIT;
}



/******************************************************************************/
   void PauseMenu::Init()
   {
      if(pauseGuis.load(UID(2044359106, 1081461747, 664758665, 3881383425)))
      {
         pauseTitle        =  &pauseGuis.getText("PauseText");      //          pauseTitle.text         = Loc::FindInterfaceNode("KEYS_GENERAL_PAUSE").text;
         
         continueBtn       =  &pauseGuis.getButton("ContinueBtn");    //        continueBtn.text        = Loc::FindInterfaceNode("CONTINUE").text;
         continueBtn->func(ContinueBtnFunc);
         
         pauseSettingsBtn  =  &pauseGuis.getButton("PauseSettingsBtn"); //      pauseSettingsBtn.text   = Loc::FindInterfaceNode("SETTINGS").text;
         pauseSettingsBtn->func(PauseSettingsBtnFunc);
         
         pauseQuitBtn      =  &pauseGuis.getButton("PauseQuitBtn");        //   pauseQuitBtn.text       = Loc::FindInterfaceNode("QUIT_GAME").text;
         pauseQuitBtn->func(QuitBtnFunc);                                  
         
         Gui += pauseGuis;
         pauseGuis.hide();
      }
   }
   void PauseMenu::Open()
   {
      pauseGuis.show();
      open = true;
   }
   void PauseMenu::Close()
   {
      pauseGuis.hide();
      open = false;
   }
   void PauseMenu::Update()
   {
      if(!open) return;
   }
PauseMenu::PauseMenu() : open( false) {}

/******************************************************************************/
