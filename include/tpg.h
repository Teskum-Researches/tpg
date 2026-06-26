#ifndef TPG_H
#define TPG_H

#include <stdbool.h>

/*
 * tpg - tiny teskum package manager
 * -----------------------------------
 * Author: gervaty
 * License: GNU General Public License v3.0
 *
 * This file is part of tpg.
 * Copyright (c) 2026, Teskum Researches
 */

#define MAX_PACKAGES 128

typedef struct {
    int force;
    int yes;

    char *packages[MAX_PACKAGES];
    int count;
} InstallArgs;

int main(int argc, char *argv[]);
int install(InstallArgs);
InstallArgs parse_install(int argc, char *argv[]);
bool package_istalled(char *pkgname);
bool register_package(char *pkgname);

#endif