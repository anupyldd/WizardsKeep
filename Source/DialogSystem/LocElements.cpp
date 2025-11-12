/******************************************************************************/
#include "stdafx.h"
/******************************************************************************/

// base element of text

/******************************************************************************/

/******************************************************************************/

/******************************************************************************/

/******************************************************************************/
   void Name::Create(const Str& inTag, const Str& inName)
   {
      tag  = inTag; 
      name = inName;
   }
   void Term::Create(const Str& inTag, const Str& inTerm)
   {
      tag  = inTag;
      term = inTerm;
   }
   void DialogOpt::Create(const Str& inTag, const Str& inOption)
   {
      tag    = inTag;
      option = inOption;
      
      optTag = S + "CONV" + Loc::SeparateTag(inTag)[2] + "_" + Loc::SeparateTag(inTag)[1];
   }
   void DialogOpt::LinkNode()
   {
      node = Loc::FindNodeByOpt(optTag);
   }
   void Line::Create(const Str& inName, const Str& inLine)
   {
      name = inName;
      line.text(inLine);
   }
   void Line::ExtractTerms()
   {
      Memc<int> opBr, clBr;
      Str s = line.str();
      for(int i = 0; i < s.length(); i++)
      {
        if(s[i]=='[') opBr.add(i);
        if(s[i]==']') clBr.add(i);
      }      
      if(opBr.elms() != clBr.elms())
      {
         LogConsole(true);
         Log(S+"Failed to properly extract terms\n");
         return;
      }           
      
      
      int size = opBr.elms();
      for(int i = size-1; i >= 0; i--)
      {
         Str term = s;
         term.trim(opBr[i]+1, (clBr[i]-1-opBr[i]));
         termsToinsert.add(term);
         s.remove(opBr[i], (clBr[i]-opBr[i]+1));
      }
      line.clear();
      line.text(s);
      
      size = opBr.elms();
      for(int i = 0; i < size; i++)
      {
         if(i != 0)
         {
            opBr[i] -= (clBr[i-1]-opBr[i-1]+1);
         }
      }
      opBr.reverseOrder(); clBr.reverseOrder();
      termIndeces = opBr;
      termEndIndeces = termIndeces;
      termCount = termsToinsert.elms();
      
      // eeeeexperiments...
      Str tempS = line.str();
      int off = 0;
      REPA(termIndeces)
      {
         Str term = Loc::FindTerm(termsToinsert[i])->term;
         tempS.insert(termIndeces[i]+off, term);
         termIndeces[i] += off;
         off += term.length();
         termEndIndeces[i] +=off;
      }
      line.clear();
      line.text(tempS);
   }
   void LineNode::Create(const Str& inTag)
   {
      tag = inTag;
      optTag = S + Loc::SeparateTag(inTag)[0] + "_" + Loc::SeparateTag(inTag)[2];
   }
   void LineNode::AddLine(const Str& inName, const Str& inLine)
   {
      lines.New().Create(inName, inLine);
   }
   void InterfaceTextNode::Create(const Str& inTag, const Str& inText)
   {
      tag  = inTag;
      text = inText;
   }
Name::Name() : tag( "Default Name Tag"), name( "Default Name") {}

Term::Term() : tag( "Default Term Tag"), term( "Default Term") {}

DialogOpt::DialogOpt() : taken( false), node( null) {}

Line::Line() : name( "Default Name That You Shouldn't Be Seeing"), termCount( 0) {}

LineNode::LineNode() : tag( "Default LineNode Tag"), optTag( "Default LineNode OptTag") {}

InterfaceTextNode::InterfaceTextNode() : tag( "Default Interface Tag"), text( "Default Interface Text") {}

/******************************************************************************/
