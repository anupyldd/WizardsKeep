/******************************************************************************/
#include "stdafx.h"
/******************************************************************************/

//Memc<BeamSpellParticles> beamSpellPartCont;



/******************************************************************************/
   void BeamSpellParticles::Update(Capsule& inShape) 
{
      main.shape = inShape;
      secondary.shape = inShape;
      
      main.update();
      secondary.update();
   }
/******************************************************************************/
