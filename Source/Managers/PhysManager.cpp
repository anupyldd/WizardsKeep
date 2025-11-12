/******************************************************************************/
#include "stdafx.h"
/******************************************************************************/
namespace PhysManager
{
   Actor       helperDirActor;               // for mouseDir
   const float helperDirActorHeight = 1.7f;
   
   
   void CreateHelperDirCtrl()
   {
      Capsule helperCapsule(0.5f, helperDirActorHeight);
      
      helperDirActor.create(helperCapsule, 0);
      helperDirActor.group(HELPER_AG);
      helperDirActor.ray(false);
      
      
      Physics.ignore(HELPER_AG, AG_CONTROLLER, true);
      Physics.ignore(HELPER_AG, PLAYER_AG, true);
      Physics.ignore(HELPER_AG, OBJECT_AG, true);         
      Physics.ignore(HELPER_AG, ENEMY_AG, true);
      Physics.ignore(HELPER_AG, ENV_AG, true);  
   
      
   }
}

/******************************************************************************/
