/******************************************************************************/
/******************************************************************************/
struct Beam // BEAM SPELLS CAUSE MEMORY LEAKS FOR SOME REASON
{
   Beam();                                          
   Beam(const Vec&inBeamStart, const Vec&inBeamEnd, float inOffset);
   
   //Actor     beamActor;
   Capsule     beamCapsule;
   Vec         beamStart;
   Vec         beamEnd;
   Vec         startMsDir;    // used when not dependant on mouse
   Vec         startPos;      // used in bsf
   float       lookAngle;
   float       endOffset;  // how much end point is offset from center beam
   float       beamRad ;
   bool        belongsToPlayer;
   bool        mouseDependant;   // if can be directed with mouse
   bool        isBSF ;            // if belongs to beam-shield-fan, then lasers draw further away
   SpellElems  elems;
   
   SparksParticles sparksStart, sparksEnd;
   
   long id1, id2;
   
   void Set(bool inBToPlayer, bool inMsDir, bool inIsBSF, const Vec& inBeamStart, const Vec& inBeamEnd, float inBeamRad, float inOffset, SpellElems& inElems);
   
   void Update();
   
   void UpdateStartPos(const Vec& inPos);
   
   void UpdateLookAngle(float inAngle);
   
   void UpdateOffset(float inChange);
   
   void Draw();
   
   void Laser();
   
   void Delete();
};
/******************************************************************************/
/******************************************************************************/
/******************************************************************************/
