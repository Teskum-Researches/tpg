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
    int major;
    int minor;
    int patch;
} Version;

typedef struct _Package Package;

struct _Package {
    char name[64];
    Version version;
    char author[64];

    Package **dependencies;
    int dependency_count;
};

typedef struct {
    Action action;

    bool force;
    bool yes;

    Package packages[MAX_PACKAGES];
    int count;
} CommandArgs;

int main(int argc, char *argv[]);
int install_package(CommandArgs);
int remove_package(CommandArgs);
CommandArgs parse_action(int argc, char *argv[]);
bool package_installed(Package package);
bool register_package(Package package);
bool unregister_package(Package package);

#endif