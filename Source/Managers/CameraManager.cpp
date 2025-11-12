/******************************************************************************/
#include "stdafx.h"
/******************************************************************************/
// MANAGES CAMERAS. who could've thought...

CameraManager camManager;  // object to control cameras through

// DEFINITIONS

void CameraManager::Init()
{
     
   // init action camera
   /*actionCamPos = {0, 0, 0};
   actionCamSpeed = 20;
   actionCamera.setSpherical(actionCamPos, 0, -0.9, 0, 10);
   
   
   // init static camera
   staticCamera.yaw = 0;
   staticCamera.pitch = -0.9;
   staticCamera.roll = 0;
   staticCamera.dist = 10; */

   
   
   // init wizard camera
   wizardCamera.yaw = 0;
   wizardCamera.pitch = -0.7f;
   wizardCamera.roll = 0;
   wizardCamera.dist = 30;
   wizardCamera.setSpherical(wizardCamPos, wizardCamera.yaw, wizardCamera.pitch, 0, wizardCamera.dist);
   
   // init helper camera
   helperCamera.yaw = 0;
   helperCamera.pitch = -0.7f;
   helperCamera.roll = 0;
   helperCamera.dist = 30;
   helperCamera.setSpherical(wizardCamPos, wizardCamera.yaw, wizardCamera.pitch, 0, wizardCamera.dist);
   
   // view settings
   //D.viewFov(DegToRad(72), FOV_Y);
   //D.viewFov(DegToRad(25), FOV_Y);
   D.viewRange(150);
   
   
   /*
   if(Elms(wizardCont))
   {
       wizardCamPos = wizardCont[0].pos();
       wizardCamera.setSpherical(wizardCamPos, 0, -0.9, 0, 10);
   }*/
   
  // default camera mode
   cameraMode = WizardCam;
   
}

void CameraManager::Update()
{
   UpdateWizardCam();
}

void CameraManager::UpdateActionCam()
{
   actionCamera.updateBegin();
   
   // camera rotation
   if(Ms.b(1))
   {
      actionCamera.transformByMouse(0, 10, CAMH_ROT); 
      Clamp(actionCamera.pitch, -0.9f, -0.9f);    // maybe later replace with proper camera collision
   }
   
   
   // camera movement
   if(Kb.b(KB_UP))
   {
      double camYaw = actionCamera.yaw;
      actionCamPos += VecD(Sin(-camYaw), 0, Cos(-camYaw)) * actionCamSpeed * Time.d();
   }
   if(Kb.b(KB_DOWN))
   {
      double camYaw = actionCamera.yaw;
      actionCamPos -= VecD(Sin(-camYaw), 0, Cos(-camYaw)) * actionCamSpeed * Time.d();
   }
   if(Kb.b(KB_LEFT)) 
   {
      double camYaw = actionCamera.yaw;
      actionCamPos -= VecD(Cos(camYaw), 0, Sin(camYaw)) * actionCamSpeed * Time.d();
   }
   if(Kb.b(KB_RIGHT)) 
   {
      double camYaw = actionCamera.yaw;
      actionCamPos += VecD(Cos(camYaw), 0, Sin(camYaw)) * actionCamSpeed * Time.d();
   }
   
   
   Clamp(actionCamPos.y, 0, 0); // so that cam at point does not go up
   
   actionCamera.dist = actionCamera.dist*ScaleFactor(Ms.wheel()*-0.2f);
   Clamp(actionCamera.dist, 1.5f, 20);  // so that camera does not go to far or too close
   
   actionCamera.setSpherical(actionCamPos, actionCamera.yaw, actionCamera.pitch, 0, actionCamera.dist);
   
   
   actionCamera.updateEnd().set();
}

void CameraManager::UpdateStaticCam()
{
   staticCamPos = mainTowerCont[0].pos();
   
   staticCamera.updateBegin();
   
   if(Ms.b(1))
   {
      staticCamera.transformByMouse(0, 10, CAMH_ROT); 
      Clamp(staticCamera.pitch, -0.9f, -0.9f);    // maybe later replace with proper camera collision
   }
   
   Clamp(staticCamPos.y, 0, 0); // so that cam at point does not go up
   
   staticCamera.dist = staticCamera.dist*ScaleFactor(Ms.wheel()*-0.2f);
   Clamp(staticCamera.dist, 10, 30);  // so that camera does not go to far or too close
   
   staticCamera.setSpherical(staticCamPos, staticCamera.yaw, staticCamera.pitch, 0, staticCamera.dist);
   
   staticCamera.updateEnd().set();
}

void CameraManager::UpdateWizardCam()  // TODO fix cam initial pos & pitch
{
   wizardCamera.updateBegin();
   
   if(playerCont.elms()) wizardCamPos = playerCont[0].pos() + Vec(0, playerCont[0].ctrl.height() / 2, 0); // + Vec(0, playerCont[0].ctrl.height(), 0);
   
   if(Ms.b(2))
   {
      wizardCamera.transformByMouse(0, 10, CAMH_ROT); 
      Clamp(wizardCamera.pitch, -0.7f, -0.7f);    
      //Clamp(wizardCamera.pitch, -1.5, -1);    
   }
   
   wizardCamera.dist = wizardCamera.dist*ScaleFactor(Ms.wheel()*-0.2f);
   Clamp(wizardCamera.dist, 10, 40);  // so that camera does not go to far or too close
   
   wizardCamera.setSpherical(wizardCamPos, wizardCamera.yaw, wizardCamera.pitch, 0, wizardCamera.dist);
                              
   //CollisionAdjust();
                              
   wizardCamera.updateEnd().set();
}

void CameraManager::UpdateCinematicCam()
{
   
}

void CameraManager::CameraPlayerSwitch()
{
   if(Kb.bp(KB_TAB))
   {
      NextCamera();
   }
   
   if(Kb.bp(KB_1)) camManager.ChangeToCamera(ActionCam);
   if(Kb.bp(KB_2)) camManager.ChangeToCamera(StaticCam);
   if(Kb.bp(KB_3)) camManager.ChangeToCamera(WizardCam);
}

void CameraManager::NextCamera()
{
   if(cameraMode == ActionCam)
   {
     cameraMode = StaticCam;
     staticCamera.set();
   }
   else if(cameraMode == StaticCam)
   {
     cameraMode = WizardCam;
     wizardCamera.set();
   }
   else
   {
      cameraMode = ActionCam;
      actionCamera.set();
   }
}

void CameraManager::ChangeToCamera(CAMERA_MODE inMode)
{
   switch(inMode)
   {
      case 0:
      cameraMode = ActionCam;
      actionCamera.set();
      break;
      
      case 1:
      cameraMode = StaticCam;
      staticCamera.set();      
      break;
      
      case 2:
      cameraMode = WizardCam;
      wizardCamera.set();
      break;
   }
}

void CameraManager::DrawCurrentMode()
{
   switch(cameraMode)
   {
      case ActionCam:
      D.text(Vec2(1, -0.9f), S + "camera mode: action");
      break;
      
      case StaticCam:
      D.text(Vec2(1, -0.9f), S + "camera mode: static");
      break;
      
      case WizardCam:
      D.text(Vec2(1, -0.9f), S + "camera mode: wizard");
      break;
      
      case CinematicCam:
      D.text(Vec2(1, -0.9f), S + "camera mode: cinematic");
      break;
   }
}
                   
                   
void CameraManager::DrawOrientation()
{
   D.text(Vec2(1, -0.8f), S + "yaw   " + ActiveCam.yaw);
   D.text(Vec2(1, -0.7f), S + "pitch " + ActiveCam.pitch);
   D.text(Vec2(1, -0.6f), S + "roll  " + ActiveCam.roll);
   D.text(Vec2(1, -0.5f), S + "dist  " + ActiveCam.dist);
   
}

void CameraManager::CollisionAdjust()
{
   
   helperCamera.updateBegin();
   
   if(Ms.b(2))
   {
      helperCamera.transformByMouse(0, 10, CAMH_ROT); 
      Clamp(helperCamera.pitch, -0.7f, -0.7f);    
      //Clamp(helperCamera.pitch, -1.5, 1);    
   }
   helperCamera.dist = helperCamera.dist*ScaleFactor(Ms.wheel()*-0.2f);
   Clamp(helperCamera.dist, 10, 40);
   
   helperCamera.setSpherical(wizardCamPos, helperCamera.yaw, helperCamera.pitch, 0, helperCamera.dist);
   
   helperCamera.updateEnd();
   
   
   Ball collBall(0.1f, helperCamera.at);
   
   Physics.move(collBall, helperCamera.matrix.pos - collBall.pos, 
             ~IndexToFlag(PLAYER_AG) & ~IndexToFlag(HELPER_AG) & ~IndexToFlag(PROJ_AG) 
             & ~IndexToFlag(FOLLOWER_AG) & ~IndexToFlag(ENEMY_AG) & ~IndexToFlag(SHIELD_AG)); 
   
   wizardCamera.updateBegin();

   //wizardCamera.setPosDir(targetPos, targetDir, targetUp);
   wizardCamera.setPosDir(collBall.pos, helperCamera.matrix.z, helperCamera.matrix.y);
   
   wizardCamera.updateEnd();
}

/******************************************************************************/
