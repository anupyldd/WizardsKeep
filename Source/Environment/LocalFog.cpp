/******************************************************************************/
#include "stdafx.h"
/******************************************************************************/

/******************************************************************************/
   void LocalFog::create(Object& obj)
   {
      super::create(obj);
      
      Matrix m(matrixScaled());
      m.normalize();
      ob = OBox(actor.box()); 
      
      if(Param *par = obj.findParam("Color"))      color       = par->asColor();
      if(Param *par = obj.findParam("Density"))    density     = par->asFlt  ();
      if(Param *par = obj.findParam("Height Fog")) heightFog   = par->asBool();
   }
   UInt LocalFog::drawPrepare()
   {
     // mesh->draw(matrix());
      return IndexToFlag(RM_BLEND);
   }
   void LocalFog::drawBlend()
   {
      if(heightFog)  HeightFogDraw(ob, density, color);
      else           FogDraw      (ob, density, color);
   }
   void LocalFog::Draw()
   {
      //if(!Frustum(ob)) return;
      
      switch(Renderer())
      {
         case RM_BLEND:
            drawBlend();
         break;    
         
         case RM_PREPARE:
            drawPrepare();
         break;        
      }
   }
/******************************************************************************/
