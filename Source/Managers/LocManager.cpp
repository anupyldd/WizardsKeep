/******************************************************************************/
#include "stdafx.h"
/******************************************************************************/

// REMOVE loc HEADER FROM THE FILE BEFORE LOADING IT

namespace Loc
{
   Memx<LineNode>  nodes;   // dialogue branches
   Memx<Name>      names;
   Memx<Term>      terms;
   Memx<DialogOpt> dialogOptions;
   Memx<InterfaceTextNode> interfaceText;
   
   Str             lang;   // tag of current app lang, like "en", "ru", etc.
   
   void Init()
   {
      if(false)
      {
         File StoryFile; 

         StoryFile.del();
         StoryFile.read(UID(3341317648, 1074747194, 629405850, 2288243626)); StoryFile.pos(0); 
         Str path = CurDir()+"/loc";
         FCreateDirs(path);
         SafeOverwrite(StoryFile, S+path+"/interface.txt");

         StoryFile.del();
         StoryFile.read(UID(3519289931, 1285103833, 3279614088, 891138330)); StoryFile.pos(0); 
         path.clear();
         path = CurDir()+"/loc";
         FCreateDirs(path);
         SafeOverwrite(StoryFile, S+path+"/dial.txt");
         
      }
        
      CurrentLang();
      ReadInterfaceLocFile();
      ReadLocFile();
   }
   
   void CurrentLang() // checks App.lang() and sets appropriate lang tag
   {
      switch(App.lang())
      {
         case LANG_ENGLISH:
            lang = "en";
         break;
         
         default:
            lang = "en";
         break;
      }
   }
   
   void ReadLocFile()
   {
      XmlData file;
      if((PUBLISH) ? (!file.load(CurDir()+"/loc/dial.txt")) : (!file.load(UID(3519289931, 1285103833, 3279614088, 891138330))))
      {
         LogConsole(true);
         Log(S+"Unable to load localization file\n");
         return;
      }
      
      Str curTag = "no tag yet";
      REPA(file.nodes)
      {
         Str tag = file.nodes[i].name;
         if(tag.length() < 4) continue;
         
         switch(CheckTag(tag))
         {
            // dialogue line
            case 0:
            {
               Str name, line;
               if(XmlParam* nameParam = file.nodes[i].findParam("char")) name = nameParam->asText();
               else name = S+"Failed to load character name with tag "+tag;
               
               if(XmlParam* lineParam = file.nodes[i].findParam(lang)) line = lineParam->asText();
               else line = S+"Failed to load dialogue line with tag "+tag;
               
               if(tag == curTag)
               {
                  nodes.last().AddLine(name, line);
               }
               else
               {
                  curTag = tag;
                  nodes.New().Create(tag);
                  nodes.last().AddLine(name, line);
               }
            }
            break;
            
            // name
            case 1:
            {
               Str name = S+"Failed to load name with tag "+tag;
               if(XmlParam* nameParam = file.nodes[i].findParam(lang)) name = nameParam->asText();
               names.New().Create(tag, name);
            }
            break;
            
            // term
            case 2:
            {
               Str term = S+"Failed to load term with tag "+tag;
               if(XmlParam* termParam = file.nodes[i].findParam(lang)) term = termParam->asText();
               terms.New().Create(tag, term);
            }
            break;
            
            // dialogue option
            case 3:
            {
               Str opt = S+"Failed to load dialog option with tag "+tag;
               if(XmlParam* optParam = file.nodes[i].findParam(lang)) opt = optParam->asText();
               dialogOptions.New().Create(tag, opt);
            }
            break;
         }
      }
      
      int nodeElms = nodes.elms();
      for(int i = 0; i < nodeElms; i++)
      {
         int lineElems = nodes[i].lines.elms();
         for(int j = 0; j < lineElems; j++)
         {
            NameTagToCharName(nodes[i].lines[j].name);
         }
      }
      
      REPA(nodes)
      {
         nodes[i].lines.reverseOrder();
      }
      REPA(nodes)
      {
         FindOption(nodes[i]);
      }
      int size = nodes.elms();
      for(int i = 0; i < size; i++)
      {
         int sz = nodes[i].lines.elms();
         for(int j = 0; j < sz; j++)
         {
            nodes[i].lines[j].ExtractTerms();
            //LogConsole(true); Log(S+nodes[i].lines[j].line.str()+'\n');
         }
      }
      REPA(dialogOptions)
      {
         dialogOptions[i].LinkNode();
      }
      
      // logging
      REPA(terms)
      {
         //LogConsole(true); Log(S+terms[i].tag+'\n');
      }
      REPA(dialogOptions)
      {
        // LogConsole(true); Log(S+dialogOptions[i].optTag+" - "+dialogOptions[i].node+'\n');
      }
      REPA(nodes)
      {
        // LogConsole(true); 
        // Log(S+nodes[i].optTag+" - "+((nodes[i].options.elms()) ? nodes[i].options[0].option : "0")+'\n');
      }
   }
   
   void ReadInterfaceLocFile()
   {
      XmlData file;
      if((PUBLISH) ? (!file.load(CurDir()+"/loc/interface.txt")) : (!file.load(UID(2952065359, 1316806944, 3931493036, 3885119630))))
      {
         LogConsole(true);
         Log(S+"Unable to load interface localization file\n");
         return;
      }
      
      REPA(file.nodes)
      {
         Str tag, text;
         if(XmlParam* textParam = file.nodes[i].findParam("en"))
         {
            tag = file.nodes[i].name;
            text = textParam->asText();
         }
         else
         {
            tag  = file.nodes[i].name;
            text = S+"Failed to load interface text with tag "+tag;
         }
         interfaceText.New().Create(tag, text);
      }
      
      // logging
      REPA(interfaceText)
      {
         //LogConsole(true); Log(S+interfaceText[i].tag + " - " + interfaceText[i].text+'\n');
      }
   }
   
/******************************************************************************/
   
   Memc<Str> SeparateTag(const Str& inTag) // breaks tag down into parts
   {
      Memc<Str> res;
      Str part;
      for(int i = 0; i < inTag.length(); i++)
      {
         if(inTag[i] == '_')
         {
            res.add(part);
            part.clear();
         }
         else
         {
            part += inTag[i];
         }
      }
      res.add(part);
      return res;
   }
   
   int CheckTag(const Str& inStr) // checks if the line is a term or a name
   {
      Str start = inStr;
      start = start.trim(0, 5);
      
      if(start == "NAME_")
      {
         return 1;
      }
      else if(start == "TERM_")
      {
         return 2;
      }
      else if(start == "DOPT_")
      {
         return 3;
      }
      else
      {
         return 0;
      }
   }
   
   void NameTagToCharName(Str& inTag) // replaces name tag with a proper name
   {
      Str tag = "NAME_";
      tag += inTag;
      inTag = FindName(tag);
   }
   
   Str FindName(const Str& inTag)
   {
      REPA(names)
      {

         if(names[i].tag == inTag)
         {
            return names[i].name;
         }
      }
      return "Name not found";
   }
   
   LineNode* FindNode(const Str& inTag)
   {
      REPA(nodes)
      {
         if(nodes[i].tag == inTag) return &nodes[i];
      }
      return null;
   }  
   
   LineNode* FindNodeByOpt(const Str& inOpt)
   {
      REPA(nodes)
      {
         if(nodes[i].optTag == inOpt)
         {
            return &nodes[i];
         }
      }
      return null;
   }
   
   void FindOption(LineNode& inNode) // must be used after nodes are sorted like in the google spreadsheet
   {
      REPA(dialogOptions)
      {
         Memc<Str> parts = SeparateTag(dialogOptions[i].tag);
         if(!dialogOptions[i].taken && 
            parts[1] == SeparateTag(inNode.tag)[2] && 
            S + "CONV" + parts[2] != SeparateTag(inNode.tag)[0]) // it's so fkn stupid lmao
         {
            inNode.options.add(dialogOptions[i]);
            dialogOptions[i].taken = true;
         }
      }
   }
   
   DialogOpt* FindOptByOpt(const Str& inOpt)
   {
      REPA(dialogOptions)
      {
         if(dialogOptions[i].option == inOpt) return &dialogOptions[i];
      }
      return null;
   }
   
   Term* FindTerm(const Str& inTag)
   {
      //Str tag = S+"TERM_"+inTag;
      REPA(terms)
      {
         //LogConsole(true); Log(S+inTag+" - "+terms[i].tag+'\n');
         if(terms[i].tag == inTag) return &terms[i];
      }
      return null;
   }
   
   InterfaceTextNode* FindInterfaceNode(const Str& inTag)
   {
      REPA(interfaceText)
      {
         if(interfaceText[i].tag == inTag) return &interfaceText[i];
      }
      return null;
   }
}

/******************************************************************************/
