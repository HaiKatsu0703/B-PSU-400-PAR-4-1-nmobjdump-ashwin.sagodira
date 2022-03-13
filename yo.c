#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <elf.h>
#include <zconf.h>
#include "sys/mman.h"


int recup_elf_info(char **av)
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
    if (fd == -1)
        perror("open: ");
    filesize = lseek(fd, 0, SEEK_END);
    data = mmap(NULL, filesize, PROT_READ, MAP_SHARED, fd, 0);
    if (data) {
        elf = (Elf64_Ehdr *)(data);
        printf("machine =  %d\n", elf->e_ident[4]);
        shdr = (Elf64_Shdr *)(data + elf->e_shoff);
        strtab = (char *)(data + shdr[elf->e_shstrndx].sh_offset);
        while(count < elf->e_shnum) {
            if (strcmp(&strtab[shdr[count].sh_name], ".symtab"))
            test = &strtab[shdr[count].sh_addr];
            printf("%p ", &strtab[shdr[count].sh_addr]);
            printf("%s\n", &strtab[shdr[count].sh_name]);
            count++;
        }
        return EXIT_SUCCESS;
    }
    perror("mmap: ");
    return EXIT_FAILURE;
}


int main(int ac, char **av)
{
    Elf64_Sym ok;
    if (ac < 2) {
        printf("Not enough arguments\n");
        return 84;
    }
    printf("%s\n", ok.st_name);
    int test = recup_elf_info(av);
    return 0;
}