/******************************************************************************/
class PauseMenu
{
public:
   
   void Init();
   
   void Open();
   
   void Close();
   
   void Update();
   
private:

   bool     open ;
   
   GuiObjs  pauseGuis;
   
   Text    *pauseTitle;
   
   Button  *continueBtn,
           *pauseSettingsBtn,
           *toMainMenuBtn, 
           *pauseQuitBtn;

public:
   PauseMenu();
};
/******************************************************************************/
/******************************************************************************/
extern PauseMenu pauseMenu;
/******************************************************************************/
