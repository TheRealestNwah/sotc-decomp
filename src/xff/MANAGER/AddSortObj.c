/* Inserts o into the sorted object list. One combined compare re-reads
 * l->mode for both sort directions, the head is kept in its own local, the
 * clamp is an if/else-if, the loop breaks to a shared append tail, and
 * o->prev is stored before o->next. */
typedef struct SortObj
{
  int pad;
  float z;
  struct SortObj *next;
  struct SortObj *prev;
} SortObj;
typedef struct
{
  SortObj **arr;
  int count;
  float scale;
  int mode;
} SortList;
void AddSortObj(SortList *l, SortObj *o)
{
  float z = o->z;
  int n = l->count;
  int i = z * l->scale;
  int k;
  int j;
  SortObj *p;
  SortObj *top;
  int mode;
  if (i >= n)
    k = n - 1;
  else if (i < 0)
    k = 0;
  else
    k = i;
  mode = l->mode;
  j = k;
  if (mode == 1)
    j = n - k - 1;
  top = l->arr[j];
  if (top == 0)
  {
    l->arr[j] = o;
    o->prev = 0;
    o->next = 0;
    return;
  }
  p = top;
  for (;;)
  {
    if ((l->mode == 0 && p->z < z) || (l->mode == 1 && z < p->z))
    {
      if (p->next == 0)
        break;
      p = p->next;
      continue;
    }
    if (p->prev == 0)
    {
      l->arr[j] = o;
      o->prev = 0;
      o->next = p;
      p->prev = o;
      return;
    }
    p->prev->next = o;
    o->prev = p->prev;
    o->next = p;
    p->prev = o;
    return;
  }
  o->next = 0;
  o->prev = p;
  p->next = o;
}
