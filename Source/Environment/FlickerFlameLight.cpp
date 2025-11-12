/******************************************************************************/
#include "stdafx.h"
/******************************************************************************/

/******************************************************************************/
   void FlickerFlameLight::create(Object &obj)
   {
      super::create(obj);
      rangeRef = range;
      posRef = pos();
      b.set(range, pos());
   }
   Bool FlickerFlameLight::update()
   {
      /*if(playerCont.elms() && Dist(pos(), playerCont[0].pos()) > 60)
      {
         cast_shadows = false;
         return true;
      }
      else
      {
         cast_shadows = true;
      } */
      
      if(!Frustum(b))
      {
         cast_shadows = false;
         return true;
      }
      else
      {
         cast_shadows = true;
      }
      
      /*
      if(timer > 0)
      {
         timer -= Time.d();
         return true;
      }
      
      timer = timerRef;
      
      float change = Sin(Time.time()) + Sin(Time.time()*2) + Sin(Time.time()*4);
      range = rangeRef;
      range += change; */
      
      return true;
   }
FlickerFlameLight::FlickerFlameLight() : timer( 0.2f), timerRef( 0.1f) {}

/******************************************************************************/
