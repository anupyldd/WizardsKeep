/******************************************************************************/
class ElemParticles
{
   Particles main, secondary;

   ElemParticles& Delete();
   
   ElemParticles& Create(const ImagePtr& inMainImage, VecI& inMainDim, Color inMainColor, int inMainElems);
   
   ElemParticles& Create(const ImagePtr& inMainImage, const ImagePtr& inSecondaryImage,
                               VecI&     inMainDim,         VecI&     inSecondaryDim,    
                               Color     inMainColor,       Color     inSecondaryColor,
                               int       inMainElems,       int       inSecondaryElems);
   
   void SetMain(float inRad, float inLife, bool inReborn=true, bool inSmoothFade=false, 
                Byte inGlow=0, float inRadRand=0, float inRadGrow=1, float inOffsetSpeed=1, 
                float inLifeRan=0, float inGlue=0, float inVelDamping=0, float inAngVel=0, 
                float inRanVel=0, Vec& inInitVel=Vec(0, 0, 0), Vec& inAccel=Vec(0, 0, 0), bool inInsideSource=true);
   
   void SetSecondary(float inRad, float inLife, bool inReborn=true, bool inSmoothFade=false, 
                     Byte inGlow=0, float inRadRand=0, float inRadGrow=1, float inOffsetSpeed=1, 
                     float inLifeRan=0, float inGlue=0, float inVelDamping=0, float inAngVel=0, 
                     float inRanVel=0, Vec& inInitVel=Vec(0, 0, 0), Vec& inAccel=Vec(0, 0, 0), bool inInsideSource=true);
   
   virtual void Draw(); // draw, can be called in following render modes : RM_BLEND, RM_PALETTE
   
   virtual void Update(                );
   virtual void Update(Capsule& inShape);
   virtual void Update(Ball&    inShape);
   virtual void Update(Vec&     inShape);
};
/******************************************************************************/
/******************************************************************************/
/******************************************************************************/
