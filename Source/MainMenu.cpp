/******************************************************************************/
#include "stdafx.h"
/******************************************************************************/
State MainMenu(MenuUpdate, MenuDraw, MenuInit, MenuShut);

GuiObjs menuGui;
Button* playBtn = null;
Button* settingsBtn = null;
Button* exitBtn = null;

bool MenuInit()
{
   
   LogConsole(true);
   Log(S + "Initializing" + '\n');
   
   
   if(menuGui.load(UID(2728247704, 1112669707, 2628099207, 2793637393)))
   {
      Gui += menuGui;
      
      playBtn = &menuGui.getButton("PlayBtn");
      playBtn->func(PlayBtnFunc);
      
      settingsBtn = &menuGui.getButton("SettingsBtn");
      settingsBtn->func(SettingsBtnFunc);
      
      exitBtn = &menuGui.getButton("ExitBtn");
      exitBtn->func(ExitBtnFunc);
      
      /******************************************************************************/
      LogConsole(true); Log(S+"Loaded menu\n");
      Keys      ::Init();
      LogConsole(true); Log(S+"Loaded keys\n");
      
      GuiManager::Init();
      LogConsole(true); Log(S+"Loaded gui manager\n");
      
      return true;
   }
   return false;
}

bool MenuUpdate()
{
   GuiManager::Update();
   return true;
}

void MenuDraw()
{
   D.clearCol(BLACK);
   Gui.draw();
}

void MenuShut()
{
   Keys::SaveToFile();
   Gui -= menuGui;
}

/******************************************************************************/

void PlayBtnFunc(ptr)
{
   GamePlay.set(1, false);
}

void SettingsBtnFunc(ptr)
{
   settingsMenu.Open();
}

void ExitBtnFunc(ptr)
{
   App.close();
}

/******************************************************************************/

void MenuHide()
{
   menuGui.hide();
}

void MenuOpen()
{
   menuGui.show();
}

/******************************************************************************/
