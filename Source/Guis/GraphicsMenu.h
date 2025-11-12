/******************************************************************************/
namespace GraphicsMenu
{
   extern GuiObjs   graphicsGui;
   extern Region   *graphicsRegion;
   extern Text     *fullscreenText,
            *resolutionText,
            *textureQualityText,
            *shadowQualityText, 
            *grassShadowsText,
            *aaText,
            *grassRangeText,
            *dofText,
            *animFoliageText,
            *motionBlurText,
            *aoText,
            *fovText;
   extern ComboBox *fullscreenCombo,
            *resolutionCombo,
            *textureQualityCombo,
            *shadowQualityCombo, 
            *grassShadowsCombo,
            *aaCombo,
            *dofCombo,
            *animFoliageCombo,
            *motionBlurCombo,
            *aoCombo;
   extern Slider   *grassRangeSlider,
            *fovSlider;
   extern Button   *resetBtn;
   extern ListColumn opt[] 
;
   extern Memx<Option> binaryOpt;
   extern Memx<Option> resOpt;
   extern Memx<Option> qualityOpt;
   extern Memx<Option> aaOpt;
   extern Memx<Option> strengthOpt;
} // namespace GraphicsMenu
/******************************************************************************/
namespace GraphicsMenu
{
   void Init();
   void LoadOptions();
   void SetOptions();
   void UpdateParams();
   void SaveToFile();
   void LoadFromFile();
   Option* FindOption(const Str& inTag);
   Str ComboBoxElmFunc(const Option& option);
   void FullscreenFunc(ptr);
   void ResolutionFunc(ptr);
   void TextureQualityFunc(ptr);
   void ShadowQualityFunc(ptr);
   void GrassShadowsFunc(ptr);
   void AAFunc(ptr);
   void DOFFunc(ptr);
   void AnimFoliageFunc(ptr);
   void MotionBlurFunc(ptr);
   void AOFunc(ptr);
   void GrassRangeFunc(ptr);
   void FOVFunc(ptr);
   void ResetToDefaults(ptr);
   void Clear();
} // namespace GraphicsMenu
/******************************************************************************/
