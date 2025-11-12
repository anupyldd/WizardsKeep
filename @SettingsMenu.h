/******************************************************************************/
class SettingsMenu
{
public:
   void Init();
   
   void SetBtnText();
   
   void Open();
   
   void Close();
   
   void Waiting();
   
   void StopWaiting();
   
   void KeyInUse();
   
   void HideKeyInUse();
   
   void Update();
   
   bool WaitingForKey();
   
   //Keys::Key*  keyToBind     = null;
   Button*     btnPressed    ;
   
   bool        open          ;
   
private:
   
   bool        waitingForKey ,
               keyInUse      ;
            
   GuiObj*     objUnderMs    ;

   Memc<BtnDesc>   desc;
            
/******************************************************************************/
            

   GuiObjs  guis, waitingGuis, graphicsGuis, audioGuis, keybindsGuis, inUseGuis;
   
   Region  *mainRegion,
           *waitingRegion,
           *inUseRegion,
           *keybindsRegion;
   
   Tabs    *tabs;

   Text    *settingsTitleText,
   
           *keysGenText,
           *keysCtrl1Text,
           *keysCtrl2Text,
            
           *keysGenPauseText,
            
           *keysCtrl1MoveText,
           *keysCtrl1AttackText,
           *keysCtrl1CamRotText,
           *keysCtrl1InteractText,
           *keysCtrl1WaterText,
           *keysCtrl1FireText,
           *keysCtrl1GroundText,
           *keysCtrl1EnergyText,
           *keysCtrl1BeamText,
           *keysCtrl1ShieldText,
           *keysCtrl1SpreadText,
           
           *keysCtrl2MoveUpText,
           *keysCtrl2MoveDownText,
           *keysCtrl2MoveLeftText,
           *keysCtrl2MoveRightText,
           *keysCtrl2WheelText,
           *keysCtrl2CamRotText,
           *keysCtrl2InteractText,
           *keysCtrl2RunText,
           
           *keysRebindPromptText,
           *keysAlreadyInUseText;
            
   Button  *closeBtn,
           *resetBtn,
           *keysGenPauseBtn,
           *keysCtrl1MoveBtn,
           *keysCtrl1AttackBtn,
           *keysCtrl1CamRotBtn,
           *keysCtrl1InteractBtn,
           *keysCtrl1WaterBtn,
           *keysCtrl1FireBtn,
           *keysCtrl1GroundBtn,
           *keysCtrl1EnergyBtn,
           *keysCtrl1BeamBtn,
           *keysCtrl1ShieldBtn,
           *keysCtrl1SpreadBtn,
           
           *keysCtrl2MoveUpBtn,
           *keysCtrl2MoveDownBtn,
           *keysCtrl2MoveLeftBtn,
           *keysCtrl2MoveRightBtn,
           *keysCtrl2AttackBtn,
           *keysCtrl2WheelBtn,
           *keysCtrl2CamRotBtn,
           *keysCtrl2InteractBtn,
           *keysCtrl2RunBtn;
            
private:
   
   Keys::Key* KeyToBind(const Str& inDesc);
   
   

public:
   SettingsMenu();
};
/******************************************************************************/
/******************************************************************************/
extern SettingsMenu settingsMenu;
/******************************************************************************/
