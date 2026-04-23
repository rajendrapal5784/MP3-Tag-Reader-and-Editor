#ifndef TAG_H
#define TAG_H

void view_tags(char *file_name);
void edit_Tag(const char *file_name);

unsigned int getSize(unsigned char *bytes);
unsigned int big_to_little(unsigned char *bytes);
void setSize(unsigned int size, unsigned char *bytes);

#endif
