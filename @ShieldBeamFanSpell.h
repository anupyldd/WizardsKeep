/******************************************************************************/
/******************************************************************************/
class ShieldBeamFanSpell : public ShieldSpell
{
public:
   
    ShieldBeamFanSpell();;
   ~ShieldBeamFanSpell();;
   
   void Set(int inShieldNum, int inBeamNum, int inPieceHealth, float inPieceDuration);
   
   void Update() override;
   
public:
   
   Memc<Beam>  beamCont;
   
   float duration;
};
/******************************************************************************/
/******************************************************************************/
/******************************************************************************/
