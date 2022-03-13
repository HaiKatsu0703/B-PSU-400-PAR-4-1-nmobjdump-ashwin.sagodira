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
#include <elf.h>
#include <stdbool.h>
#include <sys/mman.h>
#include <zconf.h>
#include "sys/mman.h"
#include "my_nm.h"


void *open_binary(char *binary, nm_t *nm)
{
    struct stat buff;
    ssize_t value = 0;
    int res_stat = stat(binary, &buff);
    int fd = open(binary, O_RDONLY);
    nm->binary = NULL;

    if (res_stat == -1)
        return NULL;
    nm->binary = malloc(sizeof(char) * buff.st_size);
    if (nm->binary == NULL)
        exit(84);
    value = read(fd, nm->binary, buff.st_size);
    if (value != buff.st_size)
        return NULL;
    nm->binary[strlen(nm->binary)] = '\0';
    close(fd);
}

bool error_handling(int ac, nm_t *nm)
{
    if (ac != 2) {
        printf("Error: Not enougth arguments\n");
        return false;
    }
    if (nm->binary[1] != 'E' || nm->binary[2] != 'L' || nm->binary[3] != 'F' ) {
        printf("Error: Not an ELF file\n");
        return false;
    }
    return true;
}

bool go_in_data(void *data, Elf64_Ehdr *elf, Elf64_Shdr *shdr, Elf64_Shdr *test)
{
    int count = 0;
    char *strtab;

    if (!data)
        return false;
    elf = (Elf64_Ehdr *)(data);
    shdr = (Elf64_Shdr *)(data + elf->e_shoff);
    strtab = (char *)(data + shdr[elf->e_shstrndx].sh_offset);
    while (count < elf->e_shnum) {
        if (strcmp(&strtab[shdr[count].sh_name], ".symtab"))
        //test = &strtab[shdr[count].sh_addr];
        printf("%p ", &strtab[shdr[count].sh_addr]);
        printf("%s\n", &strtab[shdr[count].sh_name]);
        count++;
    }
    return true;
}

bool my_mn(char **av)
{
    int fd;
    int count = 0;
    int filesize;
    void *data;
    char *strtab;
    Elf64_Ehdr *elf;
    Elf64_Shdr *shdr;
    Elf64_Shdr *test;

    fd = open(av[0], O_RDONLY);
    if (fd == -1) {
        perror("open: ");
        return false;
    }
    filesize = lseek(fd, 0, SEEK_END);
    data = mmap(NULL, filesize, PROT_READ, MAP_SHARED, fd, 0);
    if (!(go_in_data(data, elf, shdr, test)))
        return false;
    return true;
}

int main(int ac, char **av)
{
    char *str = NULL;
    nm_t nm;

    open_binary(av[1], &nm);
    if (!(error_handling(ac, &nm)))
        return 84;
    if (!(my_mn(av)))
        return 84;
    return 0;
}