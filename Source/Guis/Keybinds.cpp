/******************************************************************************/
#include "stdafx.h"
/******************************************************************************/



namespace Keys
{
   void Init()
   {
      SetDefaults();
      UpdateKeysInUse();
   }
   
/******************************************************************************/
   
   // stores the keys that are already in use, checks whenever player tries to rebind something
   Memc<Key> keysInUse;
   
   // mouse
   
   /******************************************************************************/
   
   // general
   Key PAUSE      ;              const Key*   PAUSE_DEFAULT       = null;
   
   // click (CK) scheme
   Key CK_MOVE    ;              const Key*   CK_MOVE_DEFAULT     = null;
   Key CK_ATTACK  ;              const Key*   CK_ATTACK_DEFAULT   = null;
   Key CK_CAM_ROT ;              const Key*   CK_CAM_ROT_DEFAULT  = null;  
   Key CK_INTERACT;              const Key*   CK_INTERACT_DEFAULT = null;
   
   Key CK_WATER   ;              const Key*   CK_WATER_DEFAULT    = null;
   Key CK_FIRE    ;              const Key*   CK_FIRE_DEFAULT     = null;
   Key CK_GROUND  ;              const Key*   CK_GROUND_DEFAULT   = null;
   Key CK_ENERGY  ;              const Key*   CK_ENERGY_DEFAULT   = null;
   
   Key CK_BEAM    ;              const Key*   CK_BEAM_DEFAULT     = null;
   Key CK_SHIELD  ;              const Key*   CK_SHIELD_DEFAULT   = null;
   Key CK_SPREAD  ;              const Key*   CK_SPREAD_DEFAULT   = null;      
   
   // twin stick (TS) scheme
   Key TS_UP      ;              const Key*   TS_UP_DEFAULT       = null;
   Key TS_DOWN    ;              const Key*   TS_DOWN_DEFAULT     = null;
   Key TS_LEFT    ;              const Key*   TS_LEFT_DEFAULT     = null;
   Key TS_RIGHT   ;              const Key*   TS_RIGHT_DEFAULT    = null;
   
   Key TS_WHEEL   ;              const Key*   TS_WHEEL_DEFAULT    = null;
   Key TS_ATTACK  ;              const Key*   TS_ATTACK_DEFAULT   = null;
   Key TS_CAM_ROT ;              const Key*   TS_CAM_ROT_DEFAULT  = null;
   Key TS_INTERACT;              const Key*   TS_INTERACT_DEFAULT = null; 
   Key TS_RUN     ;              const Key*   TS_RUN_DEFAULT      = null;
   
   /******************************************************************************/
   
   void SetDefaults()
   {
      PAUSE_DEFAULT       = new Key(KB_ESC);
      
      CK_MOVE_DEFAULT     = new Key(MS_LEFT);
      CK_ATTACK_DEFAULT   = new Key(MS_RIGHT);
      CK_CAM_ROT_DEFAULT  = new Key(MS_MIDDLE);  
      CK_INTERACT_DEFAULT = new Key(MS_LEFT);
   
      CK_WATER_DEFAULT    = new Key(KB_Q);
      CK_FIRE_DEFAULT     = new Key(KB_W);
      CK_GROUND_DEFAULT   = new Key(KB_E);
      CK_ENERGY_DEFAULT   = new Key(KB_R);
   
      CK_BEAM_DEFAULT     = new Key(KB_A);
      CK_SHIELD_DEFAULT   = new Key(KB_S);
      CK_SPREAD_DEFAULT   = new Key(KB_D);      
   
      TS_UP_DEFAULT       = new Key(KB_W);
      TS_DOWN_DEFAULT     = new Key(KB_S);
      TS_LEFT_DEFAULT     = new Key(KB_A);
      TS_RIGHT_DEFAULT    = new Key(KB_D);
   
      TS_WHEEL_DEFAULT    = new Key(KB_SPACE);
      TS_ATTACK_DEFAULT   = new Key(MS_LEFT);
      TS_CAM_ROT_DEFAULT  = new Key(MS_RIGHT);
      TS_INTERACT_DEFAULT = new Key(MS_LEFT);
      TS_RUN_DEFAULT      = new Key(KB_LSHIFT); 
   }
   
   void Clear()
   {
      delete PAUSE_DEFAULT; 
      
      delete CK_MOVE_DEFAULT;
      delete CK_ATTACK_DEFAULT;
      delete CK_CAM_ROT_DEFAULT; 
      delete CK_INTERACT_DEFAULT;
   
      delete CK_WATER_DEFAULT;
      delete CK_FIRE_DEFAULT;
      delete CK_GROUND_DEFAULT;
      delete CK_ENERGY_DEFAULT;
   
      delete CK_BEAM_DEFAULT;
      delete CK_SHIELD_DEFAULT;
      delete CK_SPREAD_DEFAULT;      
   
      delete TS_UP_DEFAULT;
      delete TS_DOWN_DEFAULT;
      delete TS_LEFT_DEFAULT;
      delete TS_RIGHT_DEFAULT;
   
      delete TS_WHEEL_DEFAULT;
      delete TS_ATTACK_DEFAULT;
      delete TS_CAM_ROT_DEFAULT;
      delete TS_INTERACT_DEFAULT;    
      delete TS_RUN_DEFAULT;
   }
   
   void ResetToDefault()
   {
      PAUSE          = *PAUSE_DEFAULT;
      
      CK_MOVE        = *CK_MOVE_DEFAULT;
      CK_ATTACK      = *CK_ATTACK_DEFAULT;
      CK_CAM_ROT     = *CK_CAM_ROT_DEFAULT;
      CK_INTERACT    = *CK_INTERACT_DEFAULT;
      
      CK_WATER       = *CK_WATER_DEFAULT;
      CK_FIRE        = *CK_FIRE_DEFAULT;
      CK_GROUND      = *CK_GROUND_DEFAULT;
      CK_ENERGY      = *CK_ENERGY_DEFAULT;
      
      CK_BEAM        = *CK_BEAM_DEFAULT;
      CK_SHIELD      = *CK_SHIELD_DEFAULT;
      CK_SPREAD      = *CK_SPREAD_DEFAULT;
      
      TS_UP          = *TS_UP_DEFAULT;
      TS_DOWN        = *TS_DOWN_DEFAULT;
      TS_LEFT        = *TS_LEFT_DEFAULT;
      TS_RIGHT       = *TS_RIGHT_DEFAULT;
      
      TS_WHEEL       = *TS_WHEEL_DEFAULT;
      TS_ATTACK      = *TS_ATTACK_DEFAULT;
      TS_CAM_ROT     = *TS_CAM_ROT_DEFAULT;
      TS_INTERACT    = *TS_INTERACT_DEFAULT;
      TS_RUN         = *TS_RUN_DEFAULT;
   }
   
   void SaveToFile()
   {
      XmlData file; 
      
      file.getNode("PAUSE")      .params.New().set("Key", PAUSE      .tag);
      
      file.getNode("CK_MOVE")    .params.New().set("Key", CK_MOVE    .tag);
      file.getNode("CK_ATTACK")  .params.New().set("Key", CK_ATTACK  .tag);
      file.getNode("CK_CAM_ROT") .params.New().set("Key", CK_CAM_ROT .tag);
      file.getNode("CK_INTERACT").params.New().set("Key", CK_INTERACT.tag);
      
      file.getNode("CK_WATER")   .params.New().set("Key", CK_WATER   .tag);
      file.getNode("CK_FIRE")    .params.New().set("Key", CK_FIRE    .tag);      
      file.getNode("CK_GROUND")  .params.New().set("Key", CK_GROUND  .tag);
      file.getNode("CK_ENERGY")  .params.New().set("Key", CK_ENERGY  .tag);     
      
      file.getNode("CK_BEAM")    .params.New().set("Key", CK_BEAM    .tag);
      file.getNode("CK_SHIELD")  .params.New().set("Key", CK_SHIELD  .tag);
      file.getNode("CK_SPREAD")  .params.New().set("Key", CK_SPREAD  .tag);
      
      file.getNode("TS_UP")      .params.New().set("Key", TS_UP      .tag);
      file.getNode("TS_DOWN")    .params.New().set("Key", TS_DOWN    .tag);
      file.getNode("TS_LEFT")    .params.New().set("Key", TS_LEFT    .tag);
      file.getNode("TS_RIGHT")   .params.New().set("Key", TS_RIGHT   .tag);
      
      file.getNode("TS_WHEEL")   .params.New().set("Key", TS_WHEEL   .tag);
      file.getNode("TS_ATTACK")  .params.New().set("Key", TS_ATTACK  .tag);
      file.getNode("TS_CAM_ROT") .params.New().set("Key", TS_CAM_ROT .tag);
      file.getNode("TS_INTERACT").params.New().set("Key", TS_INTERACT.tag); 
      file.getNode("TS_RUN")     .params.New().set("Key", TS_RUN     .tag); 
      
      //file.save("keybinds.txt");
      Str path = CurDir()+"/set";
         FCreateDirs(path);
         //SafeOverwrite(file, S+path+"/keybinds.txt");
      
      Clear();
   }
   
   void ReadFromFile()
   {
      XmlData file;
      if((PUBLISH) ? (!file.load(CurDir()+"/set/keybinds.txt")) : (!file.load("keybinds.txt")))
      {
         LogConsole(true);
         Log(S+"Unable to load keybinds file\n");
         return;
      }
      
      PAUSE       = Key(file.findNode("PAUSE")->findParam("Key")->asText()); 
      
      CK_MOVE     = Key(file.getNode("CK_MOVE").findParam("Key")->asText());
      CK_ATTACK   = Key(file.getNode("CK_ATTACK").findParam("Key")->asText());
      CK_CAM_ROT  = Key(file.getNode("CK_CAM_ROT").findParam("Key")->asText());
      CK_INTERACT = Key(file.getNode("CK_INTERACT").findParam("Key")->asText());
      
      CK_WATER    = Key(file.getNode("CK_WATER").findParam("Key")->asText());
      CK_FIRE     = Key(file.getNode("CK_FIRE").findParam("Key")->asText());
      CK_GROUND   = Key(file.getNode("CK_GROUND").findParam("Key")->asText());
      CK_ENERGY   = Key(file.getNode("CK_ENERGY").findParam("Key")->asText());
      
      CK_BEAM     = Key(file.getNode("CK_BEAM").findParam("Key")->asText());
      CK_SHIELD   = Key(file.getNode("CK_SHIELD").findParam("Key")->asText());
      CK_SPREAD   = Key(file.getNode("CK_SPREAD").findParam("Key")->asText());
      
      TS_UP       = Key(file.getNode("TS_UP").findParam("Key")->asText());
      TS_DOWN     = Key(file.getNode("TS_DOWN").findParam("Key")->asText());
      TS_LEFT     = Key(file.getNode("TS_LEFT").findParam("Key")->asText());
      TS_RIGHT    = Key(file.getNode("TS_RIGHT").findParam("Key")->asText());
      
      TS_WHEEL    = Key(file.getNode("TS_WHEEL").findParam("Key")->asText());
      TS_ATTACK   = Key(file.getNode("TS_ATTACK").findParam("Key")->asText());
      TS_CAM_ROT  = Key(file.getNode("TS_CAM_ROT").findParam("Key")->asText());
      TS_INTERACT = Key(file.getNode("TS_INTERACT").findParam("Key")->asText());
      TS_RUN      = Key(file.getNode("TS_RUN").findParam("Key")->asText());
   }
   
   void UpdateKeysInUse()
   {
      keysInUse.clear();
      
      keysInUse.add(Key(PAUSE)); //LogConsole(true); Log(S+keysInUse.last());
           
      keysInUse.add(Key(CK_MOVE));
      keysInUse.add(Key(CK_ATTACK));
      keysInUse.add(Key(CK_CAM_ROT));
      keysInUse.add(Key(CK_INTERACT));
      
      keysInUse.add(Key(CK_WATER));
      keysInUse.add(Key(CK_WATER));
      keysInUse.add(Key(CK_GROUND));
      keysInUse.add(Key(CK_ENERGY));
      
      keysInUse.add(Key(CK_BEAM));
      keysInUse.add(Key(CK_SHIELD));
      keysInUse.add(Key(CK_SPREAD));
      
      keysInUse.add(Key(TS_UP));
      keysInUse.add(Key(TS_DOWN));
      keysInUse.add(Key(TS_LEFT));
      keysInUse.add(Key(TS_RIGHT));
      
      keysInUse.add(Key(TS_WHEEL));
      keysInUse.add(Key(TS_ATTACK));
      keysInUse.add(Key(TS_CAM_ROT));
      keysInUse.add(Key(TS_INTERACT)); 
      keysInUse.add(Key(TS_RUN));
   }
   
/******************************************************************************/
   
   const Key INVALID_KEY("INVALID_KEY");
   
   Key FindKey(const Str& inTag)
   {
      REPA(keysInUse)
      {
         //LogConsole(true); Log(S+keysInUse[i].tag +"  -  "+ inTag+'\n');
         if(keysInUse[i].tag == inTag) return keysInUse[i];
      }
      return INVALID_KEY;
   }
   
   KB_KEY KeyFromName(const Str& inName)
   {
      for(byte i = KB_NONE; i != KB_LBR; i++)
      {
         if(Kb.keyName((KB_KEY)i) == inName) return (KB_KEY)i;
      }
      return KB_NONE;
   }
   
   bool InUse(const Key& inKey)
   {
      REPA(keysInUse)
      {
         if(inKey == keysInUse[i]) return true;
      }
      return false;
   }
   
   bool Down(const Key& k)
   {
      if(k.kb == KB_NONE)
      {
         return Ms.b(k.ms);
      }
      else
      {
         return Kb.b(k.kb);
      }
   }
   
   bool Press(const Key& k)
   {
      if(k.kb == KB_NONE)
      {
         return Ms.bp(k.ms);
      }
      else
      {
         return Kb.bp(k.kb);
      }
   }
   
   bool Double(const Key& k)
   {
      if(k.kb == KB_NONE)
      {
         return Ms.bd(k.ms);
      }
      else
      {
         return Kb.bd(k.kb);
      }
   }
}


bool MsAny()
{
   return (Ms.bp(0) || Ms.bp(1) || Ms.bp(2) || Ms.bp(3) || Ms.bp(4) || Ms.bp(5) || Ms.bp(6) || Ms.bp(7) || Ms.bp(8) ||
           Ms.bp(9) || Ms.bp(10) || Ms.bp(11) || Ms.bp(12) || Ms.bp(13) || Ms.bp(14) || Ms.bp(15) || Ms.bp(16) || Ms.bp(17));
}

int MsB() // pressed btn
{
        if(Ms.bp(0))  return 0;
   else if(Ms.bp(1))  return 1;
   else if(Ms.bp(2))  return 2;
   else if(Ms.bp(3))  return 3;
   else if(Ms.bp(4))  return 4;
   else if(Ms.bp(5))  return 5;
   else if(Ms.bp(6))  return 6;
   else if(Ms.bp(7))  return 7;
   else if(Ms.bp(8))  return 8;
   else if(Ms.bp(9))  return 9;
   else if(Ms.bp(10)) return 10;
   else if(Ms.bp(11)) return 11;
   else if(Ms.bp(12)) return 12;
   else if(Ms.bp(13)) return 13;
   else if(Ms.bp(14)) return 14;
   else if(Ms.bp(15)) return 15;
   else if(Ms.bp(16)) return 16;
   else if(Ms.bp(17)) return 17;
   else if(Ms.bp(18)) return 18;
   else if(Ms.bp(19)) return 19;
   else return -1;
}

/******************************************************************************/
namespace Keys
{
      Key::Key(const Key& src)     : tag(src.tag), kb(src.kb), ms(src.ms)  {                                      }
      Key::Key(KB_KEY inKb)        : kb(inKb), tag( "Default Key Tag"), ms( -1)                              { tag = Kb.keyName(kb)               ; }
      Key::Key(int    inMs)        : ms(inMs), tag( "Default Key Tag"), kb( KB_NONE)                              { tag = Ms.buttonName(ms)            ; }
      Key::Key(const Str& inTag)
       : tag(inTag), kb( KB_NONE), ms( -1)
      {
         if(tag == "INVALID_KEY") return;
         // deduct key from tag
         Str begin = tag; begin.trim(0, 5);
         if(begin == "Mouse")
         {
            Str num = tag; 
            num.trim(5, num.length()-5); 
            ms = Gen::StrToInt(num) - 1;
         }
         else
         {
            kb = KeyFromName(tag);
         }
      }
      Key& Key::operator=(const Key& rhs)
      {
         tag = rhs.tag;
         kb  = rhs.kb;
         ms  = rhs.ms;
         return *this;
      }
      bool Key::operator==(const Key& rhs) const
      {
         return (tag == rhs.tag && kb == rhs.kb && ms == rhs.ms);
      }
   Key::Key() : tag( "Default Key Tag"), kb( KB_NONE), ms( -1) {}

} // namespace Keys
/******************************************************************************/
