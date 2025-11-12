/******************************************************************************/
class SelectWheelBtn
{
public:
   
   void  Create (UID& inImgUID, UID& inImgH_UID);
   void  Update (void (*func)());
   bool  OverImg();
   void  Draw   ();
   void  Switch (); // switches visbility
   void  SetPos (const Vec2& inPos);
   Vec2  GetSize();
   
private:
   
   Rect     rect;
   ImagePtr img     ;
   ImagePtr imgH    ;   // btn highlight
   //bool     active  = true;   // if on screen
   bool     focused ;
   Color    pc;

public:
   SelectWheelBtn();
};
/******************************************************************************/
/******************************************************************************/
/******************************************************************************/
