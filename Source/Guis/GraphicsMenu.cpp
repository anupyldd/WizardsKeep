/******************************************************************************/
#include "stdafx.h"
/******************************************************************************/

namespace GraphicsMenu
{
   void Init()
   {
      if(graphicsGui.load(UID(2095727563, 1321037482, 3183485066, 2939972340)))
      {
         //keysGenText.text = Loc::FindInterfaceNode("KEYS_TITLE_GENERAL").text;
         graphicsRegion       = &graphicsGui.getRegion("GraphicsRegion");
         
         fullscreenText       = &graphicsGui.getText("FullscreenText"); //            fullscreenText    .text = Loc::FindInterfaceNode("GRAPHICS_FULLSCREEN")    .text;
         resolutionText       = &graphicsGui.getText("ResolutionText");   //          resolutionText    .text = Loc::FindInterfaceNode("GRAPHICS_RESOLUTION")    .text;
         textureQualityText   = &graphicsGui.getText("TextureQualityText"); //        textureQualityText.text = Loc::FindInterfaceNode("GRAPHICS_TEX_QUALITY")   .text;
         shadowQualityText    = &graphicsGui.getText("ShadowQualityText");    //      shadowQualityText .text = Loc::FindInterfaceNode("GRAPHICS_SHADOWS")       .text;
         grassShadowsText     = &graphicsGui.getText("GrassShadowText");        //    grassShadowsText  .text = Loc::FindInterfaceNode("GRAPHICS_GRASS_SHADOWS") .text;
         aaText               = &graphicsGui.getText("AAText");                   //  aaText            .text = Loc::FindInterfaceNode("GRAPHICS_EDGE_SOFT")     .text;
         grassRangeText       = &graphicsGui.getText("GrassRangeText");             //grassRangeText    .text = Loc::FindInterfaceNode("GRAPHICS_GRASS_RANGE")   .text;
         dofText              = &graphicsGui.getText("DOFText");                    //dofText           .text = Loc::FindInterfaceNode("GRAPHICS_DOF")           .text;
         animFoliageText      = &graphicsGui.getText("AnimFoliageText"); //           animFoliageText   .text = Loc::FindInterfaceNode("GRAPHICS_FOLIAGE_ANIM")  .text;
         motionBlurText       = &graphicsGui.getText("MotionBlurText");    //         motionBlurText    .text = Loc::FindInterfaceNode("GRAPHICS_MOTION_BLUR")   .text;
         aoText               = &graphicsGui.getText("AOText");              //       aoText            .text = Loc::FindInterfaceNode("GRAPHICS_AO")            .text;
         fovText              = &graphicsGui.getText("FOVText");               //     fovText           .text = Loc::FindInterfaceNode("GRAPHICS_FOV")           .text;
         
         fullscreenCombo      = &graphicsGui.getComboBox("FullscreenOptions");      fullscreenCombo      ->func(FullscreenFunc);
         resolutionCombo      = &graphicsGui.getComboBox("ResolutionOptions");      resolutionCombo      ->func(ResolutionFunc);
         textureQualityCombo  = &graphicsGui.getComboBox("TextureQualityOptions");  textureQualityCombo  ->func(TextureQualityFunc);
         shadowQualityCombo   = &graphicsGui.getComboBox("ShadowQualityOptions");   shadowQualityCombo   ->func(ShadowQualityFunc);
         grassShadowsCombo    = &graphicsGui.getComboBox("GrassShadowOptions");     grassShadowsCombo    ->func(GrassShadowsFunc);
         aaCombo              = &graphicsGui.getComboBox("AAOptions");              aaCombo              ->func(AAFunc);
         dofCombo             = &graphicsGui.getComboBox("DOFOptions");             dofCombo             ->func(DOFFunc);
         animFoliageCombo     = &graphicsGui.getComboBox("AnimFoliageOptions");     animFoliageCombo     ->func(AnimFoliageFunc);
         motionBlurCombo      = &graphicsGui.getComboBox("MotionBlurOptions");      motionBlurCombo      ->func(MotionBlurFunc);
         aoCombo              = &graphicsGui.getComboBox("AOOptions");              aoCombo              ->func(AOFunc);
         
         grassRangeSlider     = &graphicsGui.getSlider("GrassRangeSlider");         grassRangeSlider     ->func(GrassRangeFunc);
         fovSlider            = &graphicsGui.getSlider("FOVSlider");                fovSlider            ->func(FOVFunc);
         
         resetBtn             = &graphicsGui.getButton("ResetBtn");                 resetBtn->func(ResetToDefaults);
         
         LoadOptions();
         SetOptions();
        //LoadFromFile();
      }
   }
   
   void LoadOptions()
   {
      
      
      binaryOpt.New().Create("OPTION_ON", "On");
      binaryOpt.New().Create("OPTION_OFF", "Off");
      
      resOpt.New().Create("1920x1080", "1920x1080");
      resOpt.New().Create("1920x1200", "1920x1200");
      
      qualityOpt.New().Create("OPTION_HIGH", "High");
      qualityOpt.New().Create("OPTION_MEDIUM", "Medium");
      qualityOpt.New().Create("OPTION_LOW", "Low");
      
      aaOpt.New().Create("OPTION_FXAA", "FXAA");
      aaOpt.New().Create("OPTION_SMAA", "SMAA");
      aaOpt.New().Create("OPTION_OFF", "Off");
      
      strengthOpt.New().Create("OPTION_WEAK", "Weak");
      strengthOpt.New().Create("OPTION_STRONG", "Strong");
      strengthOpt.New().Create("OPTION_OFF", "Off"); 
   }
   
   void SetOptions()
   {
      fullscreenCombo->setColumns(opt, binaryOpt.elms(), true);
      fullscreenCombo->setData(binaryOpt);
      
      resolutionCombo->setColumns(opt, resOpt.elms(), true);
      resolutionCombo->setData(resOpt);
      
      textureQualityCombo->setColumns(opt, qualityOpt.elms(), true);
      textureQualityCombo->setData(qualityOpt);
      
      shadowQualityCombo->setColumns(opt, qualityOpt.elms(), true);
      shadowQualityCombo->setData(qualityOpt);
      
      grassShadowsCombo->setColumns(opt, binaryOpt.elms(), true);
      grassShadowsCombo->setData(binaryOpt);
      
      aaCombo->setColumns(opt, aaOpt.elms(), true);
      aaCombo->setData(aaOpt);
      
      dofCombo->setColumns(opt, binaryOpt.elms(), true);
      dofCombo->setData(binaryOpt);
      
      animFoliageCombo->setColumns(opt, binaryOpt.elms(), true);
      animFoliageCombo->setData(binaryOpt);
      
      motionBlurCombo->setColumns(opt, strengthOpt.elms(), true);
      motionBlurCombo->setData(strengthOpt);
      
      aoCombo->setColumns(opt, binaryOpt.elms(), true);
      aoCombo->setData(binaryOpt);
   }
   
   void UpdateParams()     // updates stuff that depends on stuff like cam distance
   {
      if(D.dofMode() != DOF_NONE) D.dofFocus(Dist(ActiveCam.at, ActiveCam.matrix.pos));
   }
   
   void SaveToFile()
   {
      XmlData file; 
      
      file.getNode("FULLSCREEN")             .params.New().set("value", binaryOpt[fullscreenCombo->absSel()].tag);
      file.getNode("RESOLUTION")             .params.New().set("value", resOpt[resolutionCombo->absSel()].tag);
      file.getNode("TEXTURE_QUALITY")        .params.New().set("value", qualityOpt[textureQualityCombo->absSel()].tag);
      file.getNode("SHADOW_QUALITY")         .params.New().set("value", qualityOpt[shadowQualityCombo->absSel()].tag);
      file.getNode("GRASS_SHADOWS")          .params.New().set("value", binaryOpt[grassShadowsCombo->absSel()].tag);
      file.getNode("AA")                     .params.New().set("value", aaOpt[aaCombo->absSel()].tag);
      file.getNode("DOF")                    .params.New().set("value", binaryOpt[dofCombo->absSel()].tag);
      file.getNode("ANIM_FOLIAGE")           .params.New().set("value", binaryOpt[animFoliageCombo->absSel()].tag);
      file.getNode("MOTION_BLUR")            .params.New().set("value", strengthOpt[motionBlurCombo->absSel()].tag);      
      file.getNode("AO")                     .params.New().set("value", binaryOpt[aoCombo->absSel()].tag);
      file.getNode("GRASS_RANGE")            .params.New().set("value", (*grassRangeSlider)());
      file.getNode("FOV")                    .params.New().set("value", (*fovSlider)()); 
      
      //file.save("graphics.txt");
      
      Str path = CurDir()+"/set";
         FCreateDirs(path);
         //SafeOverwrite(file, S+path+"/graphics.txt");
   }
   
   void LoadFromFile()
   {
      XmlData file;
      if((PUBLISH) ? (!file.load(CurDir()+"/set/graphics.txt")) : (!file.load("graphics.txt")))
      {
         LogConsole(true);
         Log(S+"Unable to load graphics settings file\n");
         return;
      }
      
      fullscreenCombo      ->set((file.findNode("FULLSCREEN")->findParam("value")->asText() == "OPTION_ON") ? 0 : 1);
      
      Str res = file.findNode("RESOLUTION")->findParam("value")->asText();
      if       (res == "1920x1080") resolutionCombo->set(0);
      else if  (res == "1920x1200") resolutionCombo->set(1);
      
      Str tq = file.findNode("TEXTURE_QUALITY")->findParam("value")->asText();
      if       (tq == "OPTION_HIGH")   textureQualityCombo->set(0);
      else if  (tq == "OPTION_MEDIUM") textureQualityCombo->set(1);
      else                             textureQualityCombo->set(2);
      
      Str sq = file.findNode("SHADOW_QUALITY")->findParam("value")->asText();
      if       (sq == "OPTION_HIGH")   shadowQualityCombo->set(0);
      else if  (sq == "OPTION_MEDIUM") shadowQualityCombo->set(1);
      else                             shadowQualityCombo->set(2);
      
      grassShadowsCombo    ->set((file.findNode("GRASS_SHADOWS")->findParam("value")->asText() == "OPTION_ON") ? 0 : 1);
      
      Str aa = file.findNode("AA")->findParam("value")->asText();
      if       (sq == "OPTION_FXAA") aaCombo->set(0);
      else if  (sq == "OPTION_SMAA") aaCombo->set(1);
      else                           aaCombo->set(2);
      
      dofCombo             ->set((file.findNode("DOF")->findParam("value")->asText() == "OPTION_ON") ? 0 : 1);
      animFoliageCombo     ->set((file.findNode("ANIM_FOLIAGE")->findParam("value")->asText() == "OPTION_ON") ? 0 : 1);
      
      Str mb = file.findNode("MOTION_BLUR")->findParam("value")->asText();
      if       (sq == "OPTION_WEAK")     motionBlurCombo->set(0);
      else if  (sq == "OPTION_STRONG")   motionBlurCombo->set(1);
      else                               motionBlurCombo->set(2);
      
      aoCombo              ->set((file.findNode("AO")->findParam("value")->asText() == "OPTION_ON") ? 0 : 1);
      
      grassRangeSlider     ->set(file.findNode("GRASS_RANGE")->findParam("value")->asFlt());
      fovSlider            ->set(file.findNode("FOV")->findParam("value")->asFlt());
   }
   
/******************************************************************************/
   
   GuiObjs   graphicsGui;
   
   Region   *graphicsRegion;
   
   Text     *fullscreenText,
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
           
   ComboBox *fullscreenCombo,
            *resolutionCombo,
            *textureQualityCombo,
            *shadowQualityCombo, 
            *grassShadowsCombo,
            *aaCombo,
            *dofCombo,
            *animFoliageCombo,
            *motionBlurCombo,
            *aoCombo;
            
   Slider   *grassRangeSlider,
            *fovSlider;
            
   Button   *resetBtn;
   
/******************************************************************************/
   
   Option* FindOption(const Str& inTag)
   {
      REPA(binaryOpt)   if(binaryOpt[i].tag     == inTag) return &binaryOpt[i];
      REPA(resOpt)      if(resOpt[i].tag        == inTag) return &resOpt[i];
      REPA(qualityOpt)  if(qualityOpt[i].tag    == inTag) return &qualityOpt[i];
      REPA(aaOpt)       if(aaOpt[i].tag         == inTag) return &aaOpt[i];
      REPA(strengthOpt) if(strengthOpt[i].tag   == inTag) return &strengthOpt[i];
      
      return null;
   }
   
   Str ComboBoxElmFunc(const Option& option) // function which transforms ComboBoxElm into a string
   {
      return S+option.opt;
   }
   
   ListColumn opt[] = 
   {
      ListColumn(ComboBoxElmFunc, 0.9f, ""),
   }; 
   
   Memx<Option> binaryOpt;
   Memx<Option> resOpt;
   Memx<Option> qualityOpt;
   Memx<Option> aaOpt;
   Memx<Option> strengthOpt;
   
/******************************************************************************/
   
   void FullscreenFunc(ptr)
   {
      if(binaryOpt[fullscreenCombo->absSel()].tag == "OPTION_ON") D.full(true);
      else D.full(false);
   }
   
   void ResolutionFunc(ptr)
   {
            if(resOpt[resolutionCombo->absSel()].tag == "1920x1080") D.mode(1920, 1080);
      else  if(resOpt[resolutionCombo->absSel()].tag == "1920x1200") D.mode(1920, 1200);
   }
   
   void TextureQualityFunc(ptr)
   {
      LogConsole(true); Log(S+"TODO: implement texture quality change function");
   }
   
   void ShadowQualityFunc(ptr)
   {
      Str cur = qualityOpt[shadowQualityCombo->absSel()].tag;
      if (cur == "OPTION_HIGH")
      {
         D.shadowMode(SHADOW_MAP);
         D.shadowSoft(3);
         D.shadowMapNum(6);
         D.shadowMapSize(2048);
         D.shadowJitter(true);
      }
      else if(cur == "OPTION_MEDIUM")
      {
         D.shadowMode(SHADOW_MAP);
         D.shadowSoft(1);
         D.shadowMapNum(3);
         D.shadowMapSize(1024);
      }
      else
      {
         D.shadowMode(SHADOW_NONE);
      }
   }
   
   void GrassShadowsFunc(ptr)
   {
      if(binaryOpt[grassShadowsCombo->absSel()].tag == "OPTION_ON") D.grassShadow(true);
      else D.grassShadow(false);
   }
   
   void AAFunc(ptr)
   {
      Str cur = aaOpt[aaCombo->absSel()].tag;
      if       (cur == "OPTION_FXAA") D.edgeSoften(EDGE_SOFTEN_FXAA);
      else if  (cur == "OPTION_SMAA") D.edgeSoften(EDGE_SOFTEN_SMAA);
      else                            D.edgeSoften(EDGE_SOFTEN_NONE);
   }
   
   void DOFFunc(ptr)
   {
      if(binaryOpt[dofCombo->absSel()].tag == "OPTION_ON")
      {
         D.dofMode(DOF_GAUSSIAN);
         D.dofRange(30);
      }
      else
      {
         D.dofMode(DOF_NONE);         
      }
   }
   
   void AnimFoliageFunc(ptr)
   {
      if(binaryOpt[animFoliageCombo->absSel()].tag == "OPTION_ON") D.bendLeafs(true);
      else D.bendLeafs(false);
   }
   
   void MotionBlurFunc(ptr)
   {
      Str cur = strengthOpt[motionBlurCombo->absSel()].tag;
      if(cur == "OPTION_WEAK")
      {
         D.motionMode(MOTION_CAMERA);
         D.motionScale(0.5f);
      }
      else if(cur == "OPTION_STRONG")
      {
         D.motionMode(MOTION_CAMERA);
         D.motionScale(1);
      }
      else
      {
         D.motionMode(MOTION_NONE);
      }
   }
   
   void AOFunc(ptr)
   {
      if(binaryOpt[aoCombo->absSel()].tag == "OPTION_ON") D.ambientMode(AMBIENT_ULTRA);
      else D.bendLeafs(AMBIENT_FLAT);
   }
   
   void GrassRangeFunc(ptr)
   {
      float range = (*grassRangeSlider)();
      D.grassRange(range * 100);
   }
   
   void FOVFunc(ptr)
   {
      float fov = (*fovSlider)();
      D.viewFov(DegToRad(Max(fov * 50, 10))); // fist set in camera manager
   }
   
/******************************************************************************/
   
   void ResetToDefaults(ptr)
   {
      // fs
      fullscreenCombo->set(0);
      
      // res
      resolutionCombo->set(0);
      
      // tex q
      textureQualityCombo->set(0);      
      
      // shad q
      shadowQualityCombo->set(0);
      
      // grass shad
      grassShadowsCombo->set(0);
      
      // aa
      aaCombo->set(0);
      
      // dof
      dofCombo->set(0);
      
      // anim fol
      animFoliageCombo->set(0);
      
      // m blur
      motionBlurCombo->set(2);
      
      // ao
      aoCombo->set(0);
      
      // grass range
      grassRangeSlider->set(1);
      
      // fov
      fovSlider->set(0.5f);
   }
   
   void Clear()
   {
      
   }
}

/******************************************************************************/
namespace GraphicsMenu
{
      void Option::Create(const Str& inTag, const Str& inOpt)
      {
         tag = inTag;
         opt = inOpt;
      }
} // namespace GraphicsMenu
/******************************************************************************/
