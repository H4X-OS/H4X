
#ifndef H4X_ELF_H
#define H4X_ELF_H
struct elfhdr {
  unsigned long magic;
  unsigned char ident[12];
  unsigned short type;
  unsigned short machine;
  unsigned int version;
  unsigned long entry;
};
#define ELF_MAGIC 0x464c457f
#endif
