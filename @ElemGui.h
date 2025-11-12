/******************************************************************************/
// gui showing currently selected elements
class ElemGui
{
public:
   
   void Init();
   
   
   void Clear();
   
   void Update();
   
   void Open();
   
   void Close();
   
   ImagePtr ImgFromEntry(SPELL_ENTRY entry);
   
private:
   
   bool open;
   int  entryCount;
   
private:

   GuiObjs   elemGuis;
   
   GuiImage *elem1Icon,
            *elem2Icon,
            *elem3Icon,
            *elem4Icon,
            *elem5Icon;
            
   ImagePtr  empty      ,
             water      ,
             fire       ,
             ground     ,
             energy     ,
             beam       ,
             shield     ,
             spread     ;
   

public:
   ElemGui();
};
/******************************************************************************/
/******************************************************************************/
extern ElemGui elemGui;
/******************************************************************************/
