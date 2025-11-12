/******************************************************************************/
#include "stdafx.h"
/******************************************************************************/

/******************************************************************************/

/******************************************************************************/
   SpellElems::SpellElems(int inWater, int inFire, int inGround, int inEnergy)
      : water(inWater), fire(inFire), ground(inGround), energy(inEnergy) {}
   SpellElems::SpellElems(const SpellElems& inElems)
      :
      shieldShape(inElems.shieldShape),
      beamShape(inElems.beamShape),
      fanShape(inElems.fanShape),
      basicShape(inElems.basicShape),
      finalShape(inElems.finalShape),
      water(inElems.water),
      fire(inElems.fire),
      ground(inElems.ground),
      energy(inElems.energy),
      damage(inElems.damage)
   {
   }
   void SpellElems::ClearElems()
   {
      shieldShape = false;
      beamShape   = false;
      fanShape    = false;
      basicShape  = false;
      
      water  = 0;
      fire   = 0;
      ground = 0;
      energy = 0;
      /*
      steam = 0;
      clay  = 0;
      ice   = 0;
      magma = 0;
      laser = 0;
      metal = 0;
      */
      damage  = 0;
      
      finalShape = NoShape;
   }
   SpellElems& SpellElems::operator=(const SpellElems& inElems)
   {
      shieldShape = inElems.shieldShape;
      beamShape   = inElems.beamShape;
      fanShape    = inElems.fanShape;
      basicShape  = inElems.basicShape;
      
      finalShape  = inElems.finalShape;
      
      water    = inElems.water;
      fire     = inElems.fire;
      ground   = inElems.ground;
      energy   = inElems.energy;
      
      damage   = inElems.damage;
      
      return *this;
   }
/******************************************************************************/
