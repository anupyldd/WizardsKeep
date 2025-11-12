/******************************************************************************/
#include "stdafx.h"
/******************************************************************************/

namespace AudioMenu
{
   void Init()
   {
      if(audioGui.load(UID(2445218062, 1279526448, 535842226, 3683869348)))
      {
         region      = &audioGui.getRegion("AudioRegion");
         
         musicText   = &audioGui.getText("MusicVolText");      //musicText.text = Loc::FindInterfaceNode("AUDIO_MUSIC").text;
         musicSlider = &audioGui.getSlider("MusicSlider");     musicSlider->func(SetMusicVolume);
      }
      
      musicSlider->set(0.5f);
      //sfxSlider.set(0);
      
      //LoadFromFile();
   }
   
   void SaveToFile()
   {
      XmlData file; 
      
      file.getNode("MUSIC")           .params.New().set("value", (*musicSlider)());
      
       Str path = CurDir()+"/set";
         FCreateDirs(path);
   }
   
   void LoadFromFile()
   {
      XmlData file;
      if((PUBLISH) ? (!file.load(CurDir()+"/set/audio.txt")) : (!file.load("audio.txt")))
      {
         LogConsole(true);
         Log(S+"Unable to load audio settings file\n");
         return;
      }
      
      musicSlider->set(file.findNode("MUSIC")->findParam("value")->asFlt());
   }
   
   GuiObjs   audioGui;
   Region   *region;
   Text     *musicText,
            *sfxText;
   Slider   *musicSlider,
            *sfxSlider;
            
/******************************************************************************/
            
   void SetMusicVolume(ptr)
   {
      SoundVolume.global((*musicSlider)());
   }
   
   void SetSFXVolume(ptr)
   {
      
   }
}

/******************************************************************************/
