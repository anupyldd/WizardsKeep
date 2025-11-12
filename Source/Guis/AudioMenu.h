/******************************************************************************/
namespace AudioMenu
{
   extern GuiObjs   audioGui;
   extern Region   *region;
   extern Text     *musicText,
            *sfxText;
   extern Slider   *musicSlider,
            *sfxSlider;
} // namespace AudioMenu
/******************************************************************************/
namespace AudioMenu
{
   void Init();
   void SaveToFile();
   void LoadFromFile();
   void SetMusicVolume(ptr);
   void SetSFXVolume(ptr);
} // namespace AudioMenu
/******************************************************************************/
