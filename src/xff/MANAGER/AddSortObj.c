#ifdef NONMATCHING /* 38 diffs: register allocation and scheduling in the list-insert loop. From a permuter run (best raw 1740), with the mode 0 comparison restored; the mode switch sits inside the loop and the insert-before path goes through a separate pointer. */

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
  int j;
} SortList;
void AddSortObj(SortList *l, SortObj *o)
{
  float z = o->z;
  SortObj *new_var2;
  int n = l->count;
  int i = z * l->scale;
  int k;
  int mode;
  int j;
  SortObj *new_var3;
  int new_var;
  SortObj *p;
  if (i < n)
  {
    k = 0;
    new_var = i >= 0;
    if (new_var)
    {
      k = i;
    }
  }
  else
  {
    k = n - 1;
  }
  mode = l->mode;
  j = k;
  if (mode == 1)
  {
    j = k;
    j = (n - j) - 1;
  }
  p = l->arr[j];
  if (p == 0)
  {
    l->arr[j] = o;
    o->prev = 0;
    o->next = 0;
    return;
  }
  new_var3 = p;
  for (;;)
  {
    switch (mode)
    {
      case 0:
        if (new_var3->z < z)
      {
        goto next;
      }
        break;

      case 1:
        if (z < new_var3->z)
      {
        goto next;
      }
        break;

    }

    new_var2 = o;
    if (new_var3->prev == 0)
    {
      l->arr[j] = o;
      new_var2->prev = 0;
      o->next = new_var3;
      new_var3->prev = o;
      return;
    }
    new_var3->prev->next = o;
    o->next = p;
    o->prev = p->prev;
    p->prev = o;
    return;
    next:
    if (p->next == 0)
    {
      o->next = 0;
      o->prev = p;
      p->next = o;
      return;
    }

    p = p->next;
  }

}
#endif
