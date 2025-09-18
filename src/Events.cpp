#include "../include/main.hpp"

/* Events class */
Events::Events(Variables *global) : global(global){
	// No statement for now
}

void Events::keypress(XKeyEvent &event){
	auto &g = this->global;
	auto &functions = g->func;
	auto &config = g->config;
	
	KeySym sym = XKeycodeToKeysym(g->dpy, (KeyCode)event.keycode, 0);
	for(const Key &key : config->keys)
		if(key.mod == event.state && key.keysym == sym)
			switch(key.code){
				case SPAWN   : functions->spawn(key.args);break;
				case FOCUS   : functions->adjust_focus(key.args);break;
				case MOVWIN  : functions->move_win_to_another_workspace(key.args);break;
				case CHGWORK : functions->change_workspace(key.args);break;
				case CHGLAY  : functions->change_layout(key.args);break;
				case ADJGAPS : functions->adjust_gaps_size(key.args);break;
				case ADJLAY  : functions->adjust_layout_value(key.args);break;
				case KILL    : functions->kill();break;
				case EXIT    : functions->exitman();break;
			}
}

void Events::buttonpress(XButtonEvent &event){
	auto &g = this->global;
	auto &functions = g->func;
	auto &config = g->config;
	
	for(const Button &button : config->buttons)
		if(button.mod == event.state && button.button == event.button)
			switch(button.code){
				case MOVRESZ  : functions->move_and_resize_window(button.args);break;
			}
}

void Events::maprequest(XMapRequestEvent &event){
	auto &g = this->global;
	auto &manager = g->man;
	auto &clients = g->clients;
	
	Client *client = clients->findClient("win", (unsigned char*)&event.window, nullptr);
	if(!client) manager->manage(event.window);
}

void Events::destroynotify(XDestroyWindowEvent &event){
	auto &g = this->global;
	auto &manager = g->man;
	auto &clients = g->clients;
	
	Client *client = g->clients->findClient("win", (unsigned char*)&event.window, clients->clients[g->selmon->tag-1]);
	if(client) manager->unmanage(client);
}

void Events::enternotify(XCrossingEvent &event){
	auto &g = this->global;
	auto &manager = g->man;
	auto &clients = g->clients;
	auto &selmon = g->selmon;

	Client *client = nullptr;
	if(event.window != g->root)
		client = clients->findClient("win", (unsigned char*)&event.window, clients->clients[selmon->tag-1]);
	
	manager->focus(client);
}

void Events::clientmessage(XClientMessageEvent &event){
	auto &g = this->global;
	auto &clients = g->clients;
	auto &manager = g->man;

	Client *client = clients->findClient("win", (unsigned char*)&event.window, nullptr);

	if(!client) return;
	if(event.message_type == g->atomsID[A_NET_WM_STATE]){
		if(event.format == 32 && (Atom)event.data.l[1] == g->atomsID[A_NET_WM_STATE_FULLSCREEN])
			manager->set_fullscreen(client, (event.data.l[0] != 0));
	}
}
