/******************************************************************************/
#include "stdafx.h"
/******************************************************************************/

namespace GeneralSettingsMenu
{
   void Init()
   {
      if(genGui.load(UID(782956477, 1104914598, 1526240702, 1820401319)))
      {
         region      = &genGui.getRegion("GenRegion");
         ctrlText    = &genGui.getText("CtrlText");      //ctrlText.text = Loc::FindInterfaceNode("GENERAL_CTRL_SCHEME").text;      
         ctrlCombo   = &genGui.getComboBox("CtrlOpt");   ctrlCombo->func(ChangeCtrlScheme);
         
         ctrlCombo->set(1);
      LogConsole(true); Log(S+"Loaded gen gui'\n");
         
         LoadOptions();
      LogConsole(true); Log(S+"Loaded gen gui options'\n");
      
      ctrlCombo->setColumns(opt, ctrlOpt.elms(), true);
      LogConsole(true); Log(S+"set columns\n");
      ctrlCombo->setData(ctrlOpt);
      LogConsole(true); Log(S+"set column data\n");
      }
      else
      {
      LogConsole(true); Log(S+"Failed to load gen menu\n");
         
      }
   }
   
   void LoadOptions()
   {
      langOpt.New() = u"Русский";
      langOpt.New() = "English";
      
      ctrlOpt.New() = "1";
      ctrlOpt.New() = "2";
   }
   
   void SetOptions()
   {
      
      ctrlCombo->setColumns(opt, ctrlOpt.elms(), true);
      LogConsole(true); Log(S+"set columns\n");
      ctrlCombo->setData(ctrlOpt);
      LogConsole(true); Log(S+"set column data\n");
   }
   
   void SaveToFile()
   {
      XmlData file; 
      
      file.getNode("CTRL")             .params.New().set("value", ctrlOpt[ctrlCombo->absSel()]);
      
      Str path = CurDir()+"/set";
         FCreateDirs(path);
         
         
      
   }
   
   void LoadFromFile()
   {
      XmlData file;
      if((PUBLISH) ? (!file.load(CurDir()+"/set/general.txt")) : (!file.load("general.txt")))
      {
         LogConsole(true);
         Log(S+"Unable to load general settings file\n");
         return;
      }
      
      int i = file.findNode("CTRL")->findParam("value")->asInt();
      ctrlCombo->set(i-1);
   }
   
/******************************************************************************/
   
   GuiObjs   genGui;
   Region   *region;
   Text     *langText,
            *ctrlText;
   ComboBox *langCombo,
            *ctrlCombo;
            
   Memx<Str> langOpt, 
             ctrlOpt;
             
   CONTROL_SCHEME ctrlScheme;
   
/******************************************************************************/
   
   Str ComboBoxElmFunc(const Str& option) // function which transforms ComboBoxElm into a string
   {
      return S+option;
   }
   
   ListColumn opt[] = 
   {
      ListColumn(ComboBoxElmFunc, 0.9f, ""),
   };
            
/******************************************************************************/
   
   void ChangeCtrlScheme(ptr)
   {
      if(ctrlOpt[ctrlCombo->absSel()] == "1") ctrlScheme = Click;
      else ctrlScheme = TwinStick;
   }
}

/******************************************************************************/
