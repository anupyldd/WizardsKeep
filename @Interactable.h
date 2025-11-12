/******************************************************************************/
class Interactable : public Game::Static
{
public:
   void create(Object& obj);
   bool update();
   
   bool Hover();
   void Describe();  // call a dialog box
   void DrawOutline();
   
private:
   
   LineNode*   description;
   bool        hover;
   Str         tag;
   
private:
   
   float       updateTimer ;

public:
   Interactable();
};
/******************************************************************************/
/******************************************************************************/
/******************************************************************************/
