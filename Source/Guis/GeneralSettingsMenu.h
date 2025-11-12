/******************************************************************************/
namespace GeneralSettingsMenu
{
   extern GuiObjs   genGui;
   extern Region   *region;
   extern Text     *langText,
            *ctrlText;
   extern ComboBox *langCombo,
            *ctrlCombo;
   extern Memx<Str> langOpt, 
             ctrlOpt;
   extern CONTROL_SCHEME ctrlScheme;
   extern ListColumn opt[] 
;
} // namespace GeneralSettingsMenu
/******************************************************************************/
namespace GeneralSettingsMenu
{
   void Init();
   void LoadOptions();
   void SetOptions();
   void SaveToFile();
   void LoadFromFile();
   Str ComboBoxElmFunc(const Str& option);
   void ChangeCtrlScheme(ptr);
} // namespace GeneralSettingsMenu
/******************************************************************************/
