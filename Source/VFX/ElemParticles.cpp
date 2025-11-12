/******************************************************************************/
#include "stdafx.h"
/******************************************************************************/

































/******************************************************************************/
   ElemParticles& ElemParticles::Delete()
   {
           main.del();
      secondary.del();
      
      return T;
   }
   ElemParticles& ElemParticles::Create(const ImagePtr& inMainImage, VecI& inMainDim, Color inMainColor, int inMainElems)
   {
      Delete();
      
      if(inMainImage)
      {
         main.create(inMainImage, inMainColor, Max(1, inMainElems), 0, 0);
         main.image_x_frames = inMainDim.x;
         main.image_y_frames = inMainDim.y;
         main.image_speed    = inMainDim.z;
      }
      
      LogConsole(true);
      Log(S+"Created Main beam particles\n");
      
      return T;
   }
   ElemParticles& ElemParticles::Create(const ImagePtr& inMainImage, const ImagePtr& inSecondaryImage,
                               VecI&     inMainDim,         VecI&     inSecondaryDim,    
                               Color     inMainColor,       Color     inSecondaryColor,
                               int       inMainElems,       int       inSecondaryElems)
   {
      Delete();
      
      if(inMainImage)
      {
         main.create(inMainImage, inMainColor, Max(1, inMainElems), 0, 0);
         main.image_x_frames = inMainDim.x;
         main.image_y_frames = inMainDim.y;
         main.image_speed    = inMainDim.z;
      }
      if(inSecondaryImage)
      {
         secondary.create(inSecondaryImage, inSecondaryColor, Max(1, inSecondaryElems), 0, 0);
         secondary.image_x_frames = inSecondaryDim.x;
         secondary.image_y_frames = inSecondaryDim.y;
         secondary.image_speed    = inMainDim.z;
      }
      
      return T;
   }
   void ElemParticles::SetMain(float inRad, float inLife, bool inReborn, bool inSmoothFade, 
                Byte inGlow, float inRadRand, float inRadGrow, float inOffsetSpeed, 
                float inLifeRan, float inGlue, float inVelDamping, float inAngVel, 
                float inRanVel, Vec& inInitVel, Vec& inAccel, bool inInsideSource)
   {
      main.reborn          = inReborn;
      main.smooth_fade     = inSmoothFade;
      main.glow            = inGlow;
      main.radius          = inRad;
      main.radius_random   = inRadRand;
      main.radius_growth   = inRadGrow;
      main.offset_speed    = inOffsetSpeed;
      main.life            = inLife;
      main.life_random     = inLifeRan;
      main.glue            = inGlue;
      main.damping         = inVelDamping;
      main.ang_vel         = inAngVel;
      main.vel_random      = inRanVel;
      main.vel_constant    = inInitVel;
      main.accel           = inAccel;
      main.inside_shape    = inInsideSource;
   }
   void ElemParticles::SetSecondary(float inRad, float inLife, bool inReborn, bool inSmoothFade, 
                     Byte inGlow, float inRadRand, float inRadGrow, float inOffsetSpeed, 
                     float inLifeRan, float inGlue, float inVelDamping, float inAngVel, 
                     float inRanVel, Vec& inInitVel, Vec& inAccel, bool inInsideSource)
   {
      secondary.reborn          = inReborn;
      secondary.smooth_fade     = inSmoothFade;
      secondary.glow            = inGlow;
      secondary.radius          = inRad;
      secondary.radius_random   = inRadRand;
      secondary.radius_growth   = inRadGrow;
      secondary.offset_speed    = inOffsetSpeed;
      secondary.life            = inLife;
      secondary.life_random     = inLifeRan;
      secondary.glue            = inGlue;
      secondary.damping         = inVelDamping;
      secondary.ang_vel         = inAngVel;
      secondary.vel_random      = inRanVel;
      secondary.vel_constant    = inInitVel;
      secondary.accel           = inAccel;
      secondary.inside_shape    = inInsideSource;
   }
   void ElemParticles::Draw() // draw, can be called in following render modes : RM_BLEND, RM_PALETTE
   {
      main     .draw();
      secondary.draw();
   }
   void ElemParticles::Update(                ) {}
   void ElemParticles::Update(Capsule& inShape) {}
   void ElemParticles::Update(Ball&    inShape) {}
   void ElemParticles::Update(Vec&     inShape) {}
/******************************************************************************/
