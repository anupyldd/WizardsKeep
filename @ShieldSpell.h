/******************************************************************************/
/******************************************************************************/
class ShieldSpell : public BaseSpell
{
public:
   
    ShieldSpell();
    ShieldSpell(int inShieldNum, bool inIsTrigger = false);
   ~ShieldSpell();
   
   void Set(int inShieldNum, int inPieceHealth, float inPieceDuration, bool inIsTrigger = false);
   
   virtual void Update();
   
public:
   
   Memc<ShieldPiece> shieldCont; 
   Memc<Beam>        beamCont;
   
   Memc<Actor> parts;
   Mems<int>   points;
   Mems<float> angles;
   
   int         shieldNum;
   bool        isTrigger;
   ObjectPtr   visuals ;
};
/******************************************************************************/
/******************************************************************************/
/******************************************************************************/
