#define _CRT_SECURE_NO_WARNINGS 
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#include "./libs/tuibox.h"

#if defined(_WIN32) || defined(__CYGWIN__)
  #define IS_WINDOWS 1
  #include <windows.h>
  #include <io.h>
  #define PATH_MAX MAX_PATH
  static char g_current[PATH_MAX];
#else
  #define IS_WINDOWS 0
  #include <unistd.h>
  #include <dirent.h>
  #include <sys/param.h>   /* PATH_MAX */
  static char g_current[PATH_MAX];
#endif

static int change_dir(const char *path)
{
#if IS_WINDOWS
  return SetCurrentDirectoryA(path) ? 0 : -1;
#else
  return chdir(path);
#endif
}

static const char *get_current_dir(void)
{
#if IS_WINDOWS
  return GetCurrentDirectoryA(sizeof(g_current), g_current) ? g_current : NULL;
#else
  return getcwd(g_current, sizeof(g_current));
#endif
}

static void list_files_here(void)
{
#if IS_WINDOWS
  WIN32_FIND_DATAA fd;
  HANDLE h = FindFirstFileA("*", &fd);
  if (h == INVALID_HANDLE_VALUE) return;
  do {
    if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
      printf("  FILE: %s\n", fd.cFileName);
  } while (FindNextFileA(h, &fd));
  FindClose(h);
#else
  struct dirent *ent;
  DIR *dir = opendir(".");
  if (!dir) return;
  while ((ent = readdir(dir))) {
    if (ent->d_name[0] == '.') continue;          /* 跳过 . / .. / 隐藏文件 */
    struct stat st;
    if (stat(ent->d_name, &st) == 0 && S_ISREG(st.st_mode))
      printf("  FILE: %s\n", ent->d_name);
  }
  closedir(dir);
#endif
}

/* Global UI struct */
ui_t u;

/* Function that runs on box click */
void click(ui_box_t *b, int x, int y){
  b->data1 = "you clicked me!";
  ui_draw(&u);
}

/* Function that runs on box hover */
void hover(ui_box_t *b, int x, int y, int down){
  b->data1 = "you hovered me!";
  ui_draw(&u);
}

void stop(){
  ui_free(&u);
  exit(0);
}

int main(){
  /* Initialize UI data structures */
  ui_new(0, &u);

  /* Add a new text box to screen 0 */
  ui_text(
    UI_CENTER_X, UI_CENTER_Y,
    "hello world!",
    0,
    click, hover,
    &u
  );

  /* Register an event on the q key */
  ui_key("q", stop, &u);

  /* Render the screen */
  ui_draw(&u);

  ui_loop(&u){
    /* Check for mouse/keyboard events */
    ui_update(&u);
  }

  return 0;
}
