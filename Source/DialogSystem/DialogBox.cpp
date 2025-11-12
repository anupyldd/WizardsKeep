/******************************************************************************/
#include "stdafx.h"
/******************************************************************************/


/******************************************************************************/

/******************************************************************************/
DialogBox dialogBox;   // main dialog box
/******************************************************************************/

void DialogBox::Init()
{
   
   if(guis.load(UID(1013805078, 1087801568, 4205449633, 1255267914)))
   {
      textBox        = &guis.getText("textBox");
      nameText       = &guis.getText("nameText");
      optionsRegion  = &guis.getRegion("optionsRegion");
      
      optionsList.padding = Vec2(0, 2);
      optionsList.focusable(false);
      
      optNext.New().Create("NEXT_LINE_OPT", ">>>");
   }
   else
   {
      LogConsole(true);
      Log(S+"Could not load dialog box");
   }
}

void DialogBox::Node(LineNode* inNode)
{
   
   textBox->clear();
   nameText->clear();
   
   nodeStep = 0;
   off = 0;
   termInd=0;
   node = inNode;
   lineOnScreen.clear();
   line.clear();
   line = node->lines[nodeStep].line;
   nameText->text = node->lines[nodeStep].name;
   speed = speedRef;
   typeTime = 0.2f;
   symbolCount=0;
   LogConsole(true); Log(S+nameText+"   "+line.str()+'\n');
      
   optionsList.del();
   ListColumn col[] = {ListColumn(MEMBER(DialogOpt, option), 0.5f, "Options")};
   optionsList.create(col, 1, true).setData(optNext);
   SetList();
   *optionsRegion += optionsList;
}

void DialogBox::Speed(float inSpeed)
{
   speed = inSpeed;
   speedRef = inSpeed;
   typeTime = inSpeed;
}

void DialogBox::Show()
{
   Gui += guis;
   onScreen = true;
}

void DialogBox::Hide()
{
   Gui -= guis;
   onScreen = false;
   node = null;
}

void DialogBox::Next()
{
   if(nodeStep < node->lines.elms()-1)
   {
      nodeStep++;
      line.clear();
      line = node->lines[nodeStep].line.str();
      nameText->text = node->lines[nodeStep].name;
      
      lineOnScreen.clear();
      speed = speedRef;
      typeTime = speed;
      symbolCount = 0;
      off=0;
      termInd=0;
      
      LogConsole(true); Log(S+line.str()+'\n');
      
      if(nodeStep == node->lines.elms()-1 && node->options.elms())
      {
         optionsList.del();
         ListColumn col[] = {ListColumn(MEMBER(DialogOpt, option), 0.5f, "Options")};
         optionsList.create(col, 1, true).setData(node->options);
         SetList();
         *optionsRegion += optionsList;
      }
      else // shows "next" option
      {
         optionsList.del();
         ListColumn col[] = {ListColumn(MEMBER(DialogOpt, option), 0.5f, "Options")};
         optionsList.create(col, 1, true).setData(optNext);
         SetList();
         *optionsRegion += optionsList;
      }
   }
   else
   {
      Hide();
   }
}

void DialogBox::Update()
{
   if(!onScreen)  return;
   if(!node)      return;
   
   optionsList.disabled(true);
   
   typeTime -= Time.d()/2;
   //LogConsole(true); Log(S+typeTime+'\n');
   
   if(typeTime <= 0 && lineOnScreen.length() != (line.length()+off))
   {
      Str term = "";
      if(node->lines[nodeStep].termIndeces.find(symbolCount) != -1) // if came to an index of a term
      {
         lineOnScreen.color(RED);
         lineOnScreen.text(line.str()[symbolCount]);
         speed = speedRef*3;
      }
      else
      {
         if(node->lines[nodeStep].termEndIndeces.find(symbolCount) != -1)
         {
            LogConsole(true); Log(S+"TERM END\n");
            lineOnScreen.color(WHITE);
            speed = speedRef;
         }
         
         lineOnScreen.text(line.str()[symbolCount]);
      }
      
      
      typeTime = speed;
      
      symbolCount++;
      
   } 
   else
   {
      if(lineOnScreen.str().length()==line.str().length()+off)
      {
         textBox->setText();
         optionsList.enabled(true);
         if(optionsList.cur != -1)
         {
            Str curOpt = optionsList.visToData(optionsList.cur)->option;
            //LogConsole(true); Log(S+curOpt+'\n');
            SelOpt(curOpt);
         }
      }
         
         
   }
   
   textBox->extra = lineOnScreen;
}

bool DialogBox::Active()
{
   return onScreen;
}

void DialogBox::Options(const LineNode& node)
{
   if(node.options.elms())
   {
      ListColumn col[] = {ListColumn(MEMBER(DialogOpt, option), 0.5f, "Options")};
      //optionsList.create(col, 1, false).setData(node);
      //*optionsRegion += optionsList;
   }
   else
   {
      
   }
}

void DialogBox::SetList()
{
   //optionsList.textSize(0.1);
   //optionsList.elmHeight(0.15);
}

void DialogBox::SelOpt(const Str& inCurOpt)
{
   if(inCurOpt == optNext[0].option)
   {
      LogConsole(true); Log(S+"Selected "+inCurOpt+". Next line\n");
      Next();
   }
   else
   {
      LogConsole(true); Log(S+"Selected "+inCurOpt+". Changing node\n");
      LineNode* nextNode = Loc::FindOptByOpt(inCurOpt)->node;
      LogConsole(true); Log(S+"Next node: "+nextNode->tag+"\n");      
      Node(nextNode);
   }
}

/******************************************************************************/
DialogBox::DialogBox() : nameText( null), textBox( null), optionsRegion( null), onScreen( false), node( null), nodeStep( 0), symbolCount( 0), speed( 0.01f), speedRef( 0.01f), typeTime( 0.01f), termInd( -1), greyText( false) {}

/******************************************************************************/
