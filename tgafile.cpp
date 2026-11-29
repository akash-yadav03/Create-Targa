#include <iostream> // this is not being used but for fun it's here
#include <cstdint>
#include <cstdio>
#include <vector>

#pragma pack(push,1)
struct header
{
    uint8_t id;
    uint8_t map_type;
    uint8_t image_type;
    uint16_t color_index;
    uint16_t color_length;
    uint8_t color_size;
    uint16_t x_origin;
    uint16_t y_origin;
    uint16_t image_width;
    uint16_t image_heigth;
    uint8_t pixel_depth;
    uint8_t image_descriptor;
};
#pragma pack(pop)

struct color
{
    uint8_t r;
    uint8_t b;
    uint8_t g;
    uint8_t a;
};

typedef std::vector<uint8_t> Vector;

int write_tga(FILE** f, header* head,Vector* databuffer,uint16_t image_width, uint16_t image_height,color color);

void setPixel(Vector* databuffer, uint16_t image_width, int x, int y, color color);

int main(){
    uint16_t IMAGE_WIDTH = 640;
    uint16_t IMAGE_HEIGHT = 640;
    uint8_t BYTES_PER_PIXEL = 4;
    header head;
    FILE * f;
    Vector databuffer(IMAGE_WIDTH * IMAGE_HEIGHT * BYTES_PER_PIXEL);
    color red = {255,0,0,255};
    bool result = write_tga(&f,&head, &databuffer,IMAGE_WIDTH,IMAGE_HEIGHT,red);
    if (result) return -1;
    return 0;
}

int write_tga(FILE** f, header* head,Vector* databuffer,uint16_t image_width, uint16_t image_height,color color){
    head->id = 0;
    head->map_type = 0;
    head->image_type = 2;
    head->color_index = 0;
    head->color_length = 0;
    head->color_size = 0;
    head->x_origin = 0;
    head->y_origin = 0;
    head->image_width = image_width;
    head->image_heigth = image_height;
    head->pixel_depth = 32;
    head->image_descriptor = 8;

    int success = fopen_s(f,"output.tga","wb");
    if (success != 0) return 1;
    fwrite(head,1,sizeof(header),*f);

    for (int y = 0; y < image_height; y++) {
        for (int x = 0; x < image_width; x++) {
        setPixel(databuffer, image_width, x, y, color);
        }
    }
    fwrite(databuffer->data(),1,databuffer->size(),*f);

    fclose(*f);
    return 0;
}

void setPixel(Vector* databuffer, uint16_t image_width, int x, int y, color color){
    int index = (y * image_width + x) * 4;
    // yes tga supports bgra so i have to change it such ways 
    (*databuffer)[index + 2] = color.r;
    (*databuffer)[index + 1] = color.g;
    (*databuffer)[index + 0] = color.b;
    (*databuffer)[index + 3] = color.a;
}