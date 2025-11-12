/******************************************************************************/
/******************************************************************************/
class BaseCharacter : public Game::Chr
{
public:
   
    BaseCharacter();
   ~BaseCharacter();
   
   void UpdateHealth(int inChange);
   void UpdateFacing(Vec inTarget);
   
   void MoveTo(const Vec& inTarget, float inOffset);
   void Stop();
   
   void SetCharSpeed(float inCharSpeed);
   
   void CheckSpeedModMat();   // checks if the character is walking over a material that modifies speed
   
public:
   
   int         health, healthRef;
   
   float       charSpeed ;
   float       speedMod ;  // for stuff like slowing down
   
   SpellElems  resistElems;
   
   CHAR_MOVE_STATE moveState ;
   
};
/******************************************************************************/
/******************************************************************************/
/******************************************************************************/
