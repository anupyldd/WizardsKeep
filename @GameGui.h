/******************************************************************************/
class GameGui
{
public:
   
   void Init();
   
   void SetKeyText();
   
   void Open();
   
   void Close();
   
   void ToggleHints();
   
   void Update();
   
   void UpdateHealthBar();
   
   
   
   
private:

   bool           open        ;
   
   float          updTimer    , 
                  updTimerRef ;
               
   const Player*  player    ;

private:
   
   GuiObjs     gameGuis;
   
   GuiImage   *waterIcon   ,
              *fireIcon    ,
              *groundIcon  ,
              *energyIcon  ,
              *beamIcon    ,
              *shieldIcon  ,
              *spreadIcon  ;
               
   Progress   *healthBar   ,
              *waterBar    ,
              *fireBar     ,
              *groundBar   ,
              *energyBar   ,
              *beamBar     ,
              *shieldBar   ,
              *spreadBar   ;
              
   Text       *waterKey    ,
              *fireKey     ,
              *groundKey   ,
              *energyKey   ,
              *beamKey     ,
              *shieldKey   ,
              *spreadKey   ;

public:
   GameGui();
};
/******************************************************************************/
/******************************************************************************/
extern GameGui gameGui;
/******************************************************************************/
