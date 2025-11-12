/******************************************************************************/
/******************************************************************************/
class SelectWheel
{
public:
   
   void Init();
   void ToggleVisibility();
   void UpdatePos();
   void Update();
   void Draw();
      
private:
   
   bool     visible ;
   float    rad;
   Vec2     pos;

   SelectWheelBtn beamBtn;
   SelectWheelBtn shieldBtn;
   SelectWheelBtn spreadBtn;
   SelectWheelBtn fireBtn;
   SelectWheelBtn waterBtn;
   SelectWheelBtn groundBtn;
   SelectWheelBtn lightningBtn;

public:
   SelectWheel();
};
/******************************************************************************/
/******************************************************************************/
/******************************************************************************/
