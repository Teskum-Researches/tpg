#ifndef TPKG_H
#define TPKG_H

#include <stdbool.h>

/*
 * tpkg - tiny teskum package manager
 * -----------------------------------
 * Author: gervaty
 * License: GNU General Public License v3.0
 *
 * This file is part of tpkg.
 * Copyright (c) 2026, Teskum Researches
 */

#define MAX_PACKAGES 128

typedef enum {
    ACTION_INSTALL,
    ACTION_REMOVE
} Action;

typedef struct {
    Action action;

    int force;
    int yes;

    char *packages[MAX_PACKAGES];
    int count;
} CommandArgs;

int main(int argc, char *argv[]);
int install_package(CommandArgs);
int remove_package(CommandArgs);
CommandArgs parse_action(int argc, char *argv[]);
bool package_istalled(char *pkgname);
bool register_package(char *pkgname);
bool unregister_package(char *pkgname);

#endif