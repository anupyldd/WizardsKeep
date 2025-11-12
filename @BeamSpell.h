/******************************************************************************/
/******************************************************************************/
class BeamSpell : public BaseSpell
{
    BeamSpell();
    BeamSpell(int inBeamNum, float inDuration, float inOffsetStep);
   ~BeamSpell();
   
   void Set(int inBeamNum, float inDuration, float inOffsetStep);
   
   void Update() override;
   
public:
   
   Memc<Beam> beamCont;
   
   int      beamNum;
   float    duration;
   float    offset     ; 
   float    offsetStep ;
};
/******************************************************************************/
/******************************************************************************/
/******************************************************************************/
