#pragma once

#include <X11/Xlib.h>
#include <X11/Xatom.h>
#include <X11/keysym.h>
#include <iostream>
#include <ctime>
#include <vector>
#include <memory>
#include <functional>
#include <cstring>
#include <initializer_list>
#include <unistd.h>

template <typename... Args>
void debugme(const char* massage, Args... args){
	FILE *ptr = fopen("/home/diandra/Documents/Coding/kawigrwm/debugme", "a");
	std::fprintf(ptr, massage, args...);
	fclose(ptr);
}

/* Enum */
enum { A_NET_SUPPORTING_WM_CHECK, A_NET_SUPPORTED, A_NET_WM_NAME, A_NET_WM_STATE, A_NET_WM_STATE_FULLSCREEN, A_UTF8STRING, A_TOTAL };
enum Code{ SPAWN, KILL, FOCUS, EXIT, MOVRESZ, CHGWORK, MOVWIN, CHGLAY, ADJGAPS };
enum LayoutCODE{ TILING_HORIZONTAL_LAYOUT, TILING_VERTICAL_LAYOUT, FULLSCREEN_LAYOUT, LAYOUTS_COUNT };
/* Arg */
union Arg{
	const void *s;
	const int i;
	const float f;
};
/* Key */
struct Key{
	unsigned int mod;
	KeySym keysym;
	unsigned int code;
	Arg args;
}; 
/* Button */
struct Button{
	unsigned int mod;
	unsigned int button;
	unsigned code;
	Arg args;
};

/* Client */
struct Client{
	char *name = nullptr;
	Window win;
	Window root;
	bool fullscreen = false;
	int x, y, width, height;
	unsigned int tag;
	Client *back = nullptr;
	Client *next = nullptr;
};
struct ClientTG{
	Client *client_head = nullptr;
	Client *client_tail = nullptr;
	Client *client_fullscreen = nullptr;
	unsigned int count;
};
/* Monitor */
struct Monitor{
	Client *select = nullptr;
	Client *prev_select = nullptr;
	LayoutCODE layout;
	unsigned int tag;
};

class Manager; class Events; class Functions; class Layout; class ClientList;
struct Configuration;
struct Variables{
	Display *dpy;
	Window root = None, windowdummy = None;
	int screen;
	int width_m, height_m;
	Atom atomsID[A_TOTAL];
	bool running = true;
	Manager *man;
	std::unique_ptr<Functions> func;
	std::unique_ptr<Events> event;
	std::unique_ptr<Monitor> selmon;
	std::unique_ptr<Layout> layout;
	std::unique_ptr<ClientList> clients;
	std::unique_ptr<Configuration> config;
};

// Configuration
#include "../include/config.hpp"

/* ## Forward Decleration ## */
/* Manager class */
class Manager{
private:
Variables *global;
public:
Manager(Variables *global);
void err_msg(const std::string &massage);
Display *open();
void init();
void cleanup();
void close();
void run();
void grabbuttons(Window w);
void manage(Window w);
void unmanage(Client *c);
void focus(Client *c);
void map_or_unmap(std::string opt, ClientTG *which_tag, std::string list_mode, std::initializer_list<Client*> lists);
void arrange_window(ClientTG *tagsel);
void warp_pointer(Window win, int width, int height);
void set_fullscreen(Client *client, bool fullscreen);
};

/* Layout */
class Layout{
private:
Variables *global;
public:
void (Layout::*layouts[LAYOUTS_COUNT])(ClientTG*);
Layout(Variables *global);
void horizontal_tiling(ClientTG *tagsel);
void vertical_tiling(ClientTG *tagsel);
void fullscreen(ClientTG *tagsel);
};

/* Events class */
class Events{
private:
Variables *global;
public:
Events(Variables *global);
void keypress(XKeyEvent &event);
void buttonpress(XButtonEvent &event);
void maprequest(XMapRequestEvent &event);
void destroynotify(XDestroyWindowEvent &event);
void enternotify(XCrossingEvent &event);
void clientmessage(XClientMessageEvent &event);
void cm_debug(XClientMessageEvent &event, Client *client);
};

/* Functions class */
class Functions{
private:
Variables *global;
public:
Functions(Variables *global);
void spawn(const Arg &args);
void exitman();
void kill();
void move_and_resize_window(const Arg &args);
void adjust_focus(const Arg &args);
void change_workspace(const Arg &args);
void move_win_to_another_workspace(const Arg &args);
void change_layout(const Arg &args);
void adjust_gaps_size(const Arg &args);
private:
void debug_workspace(const char* msg);
};

/* ClientList */
class ClientList{
private:
Variables *global;
public:
std::vector<ClientTG*> clients;
ClientList(Variables *global);
void cleanup();
Client *createNewClient(Window w);
Client *findClient(std::string opt, unsigned char *data, ClientTG *current_tag);
void deleteClient(Client *c);
void moveClientToAnotherTag(Client *select, int i_dest_tag);
void debug_client(Client *client, const char* info);
private:
void removeClientFromTag(Client *select, ClientTG *tagsel);
void addClientToTag(Client *select, ClientTG *dest_tag);
void assign(Client *c, Window w);
};
