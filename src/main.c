/*
** EPITECH PROJECT, 2022
** Epitech [WSL: Ubuntu]
** File description:
** main
*/

#include <dlfcn.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include "my_nm.h"


char *open_binary(char *binary)
{
    struct stat buff;
    ssize_t value = 0;
    int res_stat = stat(binary, &buff);
    int fd = open(binary, O_RDONLY);
    char *str = NULL;

    if (res_stat == -1)
        return NULL;
    str = malloc(sizeof(char) * buff.st_size);
    if (str == NULL)
        exit(84);
    value = read(fd, str, buff.st_size);
    if (value != buff.st_size)
        return NULL;
    str[strlen(str)] = '\0';
    close(fd);
    return str;
}

int main(int ac, char **av)
{
    if (ac != 2) {
        printf("Error: Not enougth arguments\n");
        return 84;
    }
    char *str = NULL;
    str = open_binary(av[1]);
    if (str[1] != 'E' || str[2] != 'L' || str[3] != 'F' ) {
        printf("Error: Not an ELF file\n");
        return 84;
    }
    return 0;
}