#pragma once

#define checkrsx(st) {								\
	if (Utils::checkError(option, st)) {			\
		return syntax;								\
	}												\
}

#define checkrdt(st) {								\
	if (Utils::checkError(option, st)) {			\
		return data;								\
	}												\
}

#define checkrst(st) {								\
	if (Utils::checkError(option, st)) {			\
		return st;									\
	}												\
}

#define checkrdef(st) {								\
	if (Utils::checkError(option, st)) {			\
		return {};									\
	}												\
}

#define checkr(st) {								\
	if (Utils::checkError(option, st)) {			\
		return;										\
	}												\
}

#define checkout(st) {								\
	if (!st) {										\
		return st;									\
	}												\
}

#define checkv(st) {								\
	Utils::checkError(option, st);					\
}