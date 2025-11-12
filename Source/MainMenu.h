/******************************************************************************/
extern State MainMenu;
extern GuiObjs menuGui;
extern Button* playBtn ;
extern Button* settingsBtn ;
extern Button* exitBtn ;
/******************************************************************************/
bool MenuInit();
bool MenuUpdate();
void MenuDraw();
void MenuShut();
void PlayBtnFunc(ptr);
void SettingsBtnFunc(ptr);
void ExitBtnFunc(ptr);
void MenuHide();
void MenuOpen();
/******************************************************************************/
