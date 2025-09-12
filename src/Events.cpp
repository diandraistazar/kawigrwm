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
	
	if(!clients->findClient(event.window, nullptr))
		manager->manage(event.window);
}

void Events::destroynotify(XDestroyWindowEvent &event){
	auto &g = this->global;
	auto &manager = g->man;
	auto &clients = g->clients;
	
	Client *c = nullptr;
	if((c = g->clients->findClient(event.window, clients->clients[g->selmon->tag-1])))
		manager->unmanage(c);
}

void Events::enternotify(XCrossingEvent &event){
	auto &g = this->global;
	auto &manager = g->man;
	auto &clients = g->clients;
	
	Client *c = event.window != g->root ? g->clients->findClient(event.window, clients->clients[g->selmon->tag-1]) : nullptr;
	manager->focus(c);
}

void Events::clientmessage(XClientMessageEvent &event){
	auto &g = this->global;
	auto &clients = g->clients;
	auto &manager = g->man;

	Client *client = clients->findClient(event.window, nullptr);

	cm_debug(event, client); /* only debug */

	if(!client) return;
	if(event.message_type == g->atomsID[A_NET_WM_STATE]){
		if(event.format == 32 && (Atom)event.data.l[1] == g->atomsID[A_NET_WM_STATE_FULLSCREEN])
			manager->set_fullscreen(client, (event.data.l[0] != 0));
	}
}

void Events::cm_debug(XClientMessageEvent &event, Client *client){
	auto &g = this->global;

	debugme("\nClient       : %s\n", (client ? client->name : "NOT_MANAGE_YET"));
	debugme("Message_type : %s\n", XGetAtomName(g->dpy, event.message_type));
	debugme("Format       : %d\n", event.format);
	
	if(event.format == 32){
		for(int i = 0; i < 5; i++)
			if(event.data.l[i] != 0)
				debugme("Data(%d)      : %s (%ld)\n", i, XGetAtomName(g->dpy, (Atom)event.data.l[i]), event.data.l[i]);
	}

	else if(event.format == 16){
		for(int i = 0; i < 10; i++)
			if(event.data.s[i] != 0)
				debugme("Data(%d)      : %s (%ld)\n", i, XGetAtomName(g->dpy, (Atom)event.data.s[i]), event.data.s[i]);
	}

	else if(event.format == 8){
		for(int i = 0; i < 20; i++)
				debugme("Data(%d)      : %c\n", i, event.data.b[i]);
	}
}
