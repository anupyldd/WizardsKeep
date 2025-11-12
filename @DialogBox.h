/******************************************************************************/
/******************************************************************************/
class DialogBox
{
public:
   
   void    Init();
   void    Node(LineNode* inNode);
   void   Speed(float inSpeed);      // set speed
   void    Show();
   void    Hide();
   void    Next();
   void  Update();
   bool  Active();
   void Options(const LineNode& node);
   void SetList(); // sets list params like txt size
   void  SelOpt(const Str& inCurOpt);

private:
   
   GuiObjs   guis;
   Text*     nameText      ;
   Text*     textBox       ;
   Region*   optionsRegion ;
   List<DialogOpt> optionsList;
   Mems<DialogOpt> optNext;     // used when no other options present
   
   bool      onScreen      ;
   
   LineNode* node ;       // ptr to current line node
   uint      nodeStep ;
   uint      symbolCount ;
   Str       name;
   StrEx     line, lineOnScreen;      // text currently drawn on screen
   float     speed , speedRef ;         // text typing speed, default = 5
   float     typeTime ; // was int
   int       off; // offset for terms
   int       termInd ;
   
private:
   
   TextStyle normalText;
   TextStyle termText;
   
   bool      greyText ;

public:
   DialogBox();
};
/******************************************************************************/
/******************************************************************************/
extern DialogBox dialogBox;
/******************************************************************************/
