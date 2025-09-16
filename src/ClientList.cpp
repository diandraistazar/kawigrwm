#include "../include/main.hpp"

/* ClientList */
ClientList::ClientList(Variables *global) : global(global){
	auto &g = this->global;
	
	for(int index = g->config->tags; index; index--)
		clients.push_back(new ClientTG);
}

void ClientList::cleanup(){
	auto &g = this->global;
	auto &config = g->config;

	for(int workspace = config->tags-1; workspace >= 0; workspace--){
		ClientTG *current_tag = clients[workspace];
		Client *current = current_tag->client_head;
		
		while(current){
			Client *temp = current;
			current = current->next;
			XFree(temp->name);

			delete temp;
		}

		delete current_tag;
		clients.pop_back();
	}
}

Client *ClientList::createNewClient(Window w){
	auto &g = this->global;

	ClientTG *current_tag = clients[g->selmon->tag-1];
	Client *new_client = new Client;
	
	addClientToTag(new_client, current_tag);
	assign(new_client, w);
	return new_client;
}

Client *ClientList::findClient(std::string opt, unsigned char *data, ClientTG *current_tag){
	auto &g = this->global;
	auto &clients = g->clients;

	int index = 0;
	Client *temp = nullptr;

	if(current_tag){
		for(temp = current_tag->client_head; temp; temp = temp->next){
			if((opt == "win" && temp->win == *(Window*)data)
			|| (opt == "index" && index == *(int*)data))
				return temp;
			index++;
			}
	}
	else
		for(int i = clients->clients.size(); i; i--){
			temp = findClient(opt, data, clients->clients[i-1]);
			if(temp)
				return temp;
		}
	return nullptr;
}

void ClientList::deleteClient(Client *c){
	auto &g = this->global;
	
	ClientTG *current_tag = clients[g->selmon->tag-1];
	removeClientFromTag(c, current_tag);
	XFree(c->name);
	delete c;
}

void ClientList::moveClientToAnotherTag(Client *select, int i_dest_tag){
	ClientTG *source_tag = clients[select->tag-1];
	ClientTG *dest_tag = clients[i_dest_tag-1];

	removeClientFromTag(select, source_tag);
	addClientToTag(select, dest_tag);
	select->tag = i_dest_tag;
}

/* Private */
void ClientList::removeClientFromTag(Client *select, ClientTG *tagsel){
	Client *back, *next;

	if(!tagsel || !tagsel->client_head) return;

	back = select->back;
	next = select->next;

	if(back) back->next = next;
	else tagsel->client_head = next;

	if(next) next->back = back;
	else tagsel->client_tail = back;

	select->back = nullptr;
	select->next = nullptr;
	
	if(select == tagsel->client_fullscreen)
		tagsel->client_fullscreen = nullptr;

	tagsel->count--;
}

void ClientList::addClientToTag(Client *select, ClientTG *tagsel){
	if(!tagsel) return;

	if(tagsel->client_head){
		tagsel->client_tail->next = select;
		select->back = tagsel->client_tail;
	}
	else{
		tagsel->client_head = select;
	}

	tagsel->client_tail = select;
	if(select->fullscreen)
		tagsel->client_fullscreen = select;

	tagsel->count++;
}

void ClientList::assign(Client *c, Window w){
	auto &g = this->global;
	if(!c) return;

	XWindowAttributes wa;
	XGetWindowAttributes(g->dpy, w, &wa);
	
	XFetchName(g->dpy, w, &c->name);
	c->win = w;
	c->root = wa.root;
	c->tag = g->selmon->tag;
	c->x = wa.x;
	c->y = wa.y;
	c->width = g->width_m;
	c->height = g->height_m;
}

void ClientList::debug_client(Client *client, const char* info){
	debugme("\n[%s]\n", info);
	debugme("Client  : %s\n", client->name);
	debugme("win     : %ld\n", client->win);
	debugme("root    : %ld\n", client->root);
	debugme("fullscrn: %s\n", client->fullscreen ? "true" : "false");
	debugme("x & y   : %d & %d\n", client->x, client->y);
	debugme("w & h   : %d & %d\n", client->width, client->height);
	debugme("tag     : %d\n", client->tag);
}
