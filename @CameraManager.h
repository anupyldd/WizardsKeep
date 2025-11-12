/******************************************************************************/
// MANAGES CAMERAS. who could've thought...
class CameraManager
{
public:
   
   void Init();
   
   void Update();
   void UpdateActionCam();
   void UpdateStaticCam(); 
   void UpdateWizardCam();
   void UpdateCinematicCam();
   
   void CameraPlayerSwitch();    // checks all manual camera changes done by player
   void NextCamera();      // changes to next camera
   void ChangeToCamera(CAMERA_MODE inMode);  // change to specific camera
   
   void DrawCurrentMode();
   void DrawOrientation();
   
   void CollisionAdjust(); // detects collision and adjusts camera according to it
   
private:
   
   Camera actionCamera;    // moves around the field, controlled with arrows
   Camera staticCamera;    // centered on the tower
   Camera wizardCamera;    // follows the wizard position
   Camera cinematicCamera; // for cutscenes, not available to player
   Camera helperCamera;    // for collision detection
   
   CAMERA_MODE cameraMode;
   
   VecD actionCamPos;
   VecD staticCamPos;
   VecD wizardCamPos;
   
   double actionCamSpeed;
   
   //VecD camAim(0, 0, 0);   // not used?
   
   
};
/******************************************************************************/
/******************************************************************************/
extern CameraManager camManager;
/******************************************************************************/
