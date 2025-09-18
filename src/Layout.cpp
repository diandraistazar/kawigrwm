#include "../include/main.hpp"

Layout::Layout(Variables *global) : global(global){
	layouts[TILING_HORIZONTAL_LAYOUT] = &Layout::horizontal_tiling;
	layouts[TILING_VERTICAL_LAYOUT] = &Layout::vertical_tiling;
	layouts[TILING_BOX_LAYOUT] = &Layout::box_tiling;
	layouts[FULLSCREEN_LAYOUT] = &Layout::fullscreen;
}

void Layout::horizontal_tiling(ClientTG *tagsel){
	auto &g = this->global;
	auto &config = g->config;

	int base = g->width_m / tagsel->count;
	int remains = g->width_m % tagsel->count;
	int i = 0;

	for(Client *selected = tagsel->client_head; selected; selected = selected->next){
		selected->width = base + ((int)tagsel->count == i+1 ? remains : 0) - (config->gaps * 2);
		selected->height = g->height_m - (config->gaps * 2);
		selected->x = base * i + config->gaps;
		selected->y = config->gaps;

		XMoveResizeWindow(g->dpy, selected->win, selected->x, selected->y, selected->width, selected->height);
		i++;
	}
}

void Layout::vertical_tiling(ClientTG *tagsel){
	auto &g = this->global;
	auto &config = g->config;

	int base = g->height_m / tagsel->count;
	int remains = g->height_m % tagsel->count;
	int i = tagsel->count;

	for(Client *selected = tagsel->client_head; selected; selected = selected->next){
		selected->width = g->width_m - (config->gaps * 2);
		selected->height = base + ((int)tagsel->count == i ? remains : 0) - (config->gaps * 2);
		selected->x = config->gaps;
		selected->y = base * (i-1) + config->gaps;
		XMoveResizeWindow(g->dpy, selected->win, selected->x, selected->y, selected->width, selected->height);
		i--;
	}
}

void Layout::fullscreen(ClientTG *tagsel){
	auto &g = this->global;

	Client *selected = tagsel->client_fullscreen;
	XMoveResizeWindow(g->dpy, selected->win, 0, 0, g->width_m, g->height_m);
}

void Layout::box_tiling(ClientTG *tagsel){
	auto &g = this->global;
	auto &config = g->config;

	int levels = -1, index = -1;
	int levels_calculate = ((tagsel->count / config->box_length_layout) + (tagsel->count % config->box_length_layout != 0 ? 1 : 0));
	int vertical = g->height_m / levels_calculate;
	int vertical_remains = g->height_m % levels_calculate;
	int horizontal = 0;
	int horizontal_remains = 0;
	int clients_remain = tagsel->count % config->box_length_layout;

	for(Client *client = tagsel->client_head; client; client = client->next){
		if(index == config->box_length_layout || (levels == -1 && index == -1)){
			levels++;
			index = 0;

			bool cond_t = levels == levels_calculate-1 && clients_remain != 0;
			horizontal = g->width_m / (cond_t ? clients_remain : config->box_length_layout);
			horizontal_remains = g->width_m % (cond_t ? clients_remain : config->box_length_layout);
		}

		client->x = index * horizontal + (config->gaps);
		client->y = levels * vertical + (config->gaps);
		client->width = horizontal + (index == config->box_length_layout-1 ? horizontal_remains : 0) - (config->gaps * 2);
		client->height = vertical + (index == config->box_length_layout-1 ? vertical_remains : 0) - (config->gaps * 2);

		XMoveResizeWindow(g->dpy, client->win, client->x, client->y, client->width, client->height);
		index++;
	}
}
