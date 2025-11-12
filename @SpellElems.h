/******************************************************************************/
/******************************************************************************/
struct SpellElems
{
   bool shieldShape;
   bool beamShape;
   bool fanShape;
   bool basicShape;
   
   // main elems
   uint water;
   uint fire;
   uint ground;
   uint energy;
   // stats
   int damage;   // base damage
   
   // final type
   SPELL_SHAPE finalShape;
   
/******************************************************************************/
   
   SpellElems() = default;
   SpellElems(int inWater, int inFire, int inGround, int inEnergy);
   SpellElems(const SpellElems& inElems);
   
/******************************************************************************/
   
   void ClearElems();
   
/******************************************************************************/
   
   SpellElems& operator=(const SpellElems& inElems);
};
/******************************************************************************/
/******************************************************************************/
/******************************************************************************/
