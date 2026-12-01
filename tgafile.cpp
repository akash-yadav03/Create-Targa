#include <iostream> // this is not being used but for fun it's here
#include <cstdint>
#include <cstdio>
#include <vector>
#include <cmath>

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

struct Color
{
    uint8_t r;
    uint8_t b;
    uint8_t g;
    uint8_t a;
};

struct Co_Ordinates
{
    uint16_t x;
    uint16_t y;
};

typedef std::vector<uint8_t> Vector;

int write_tga(FILE** f, header* head,Vector &databuffer,uint16_t image_width, uint16_t image_height);

void setPixel(Vector* databuffer, uint16_t image_width, int x, int y, Color color);

void create_header(header* head, uint16_t image_width,uint16_t image_height);

void create_buffer(Vector& databuffer, uint16_t image_width);

void create_line(Co_Ordinates A, Co_Ordinates B,uint16_t image_width, Vector& databuffer, Color color);

int main(){
    uint16_t IMAGE_WIDTH = 640;
    uint16_t IMAGE_HEIGHT = 640;
    uint8_t BYTES_PER_PIXEL = 4;
    header head;
    FILE * f;
    Vector databuffer(IMAGE_WIDTH * IMAGE_HEIGHT * BYTES_PER_PIXEL);
    bool result = write_tga(&f,&head, databuffer,IMAGE_WIDTH,IMAGE_HEIGHT);
    if (result) return -1;
    return 0;
}

int write_tga(FILE** f, header* head,Vector& databuffer,uint16_t image_width, uint16_t image_height){
    
    create_header(head,image_width,image_height);

    int success = fopen_s(f,"output.tga","wb");
    if (success != 0) return 1;
    fwrite(head,1,sizeof(header),*f);

    create_buffer(databuffer ,image_width);
    fwrite(databuffer.data(),1,databuffer.size(),*f);

    fclose(*f);
    return 0;
}

void setPixel(Vector* databuffer, uint16_t image_width, int x, int y, Color color){
    int index = (y * image_width + x) * 4;
    // yes tga supports bgra so i have to change it such ways 
    (*databuffer)[index + 2] = color.r;
    (*databuffer)[index + 1] = color.g;
    (*databuffer)[index + 0] = color.b;
    (*databuffer)[index + 3] = color.a;
}

void create_header(header* head, uint16_t image_width,uint16_t image_height){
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
    head->image_descriptor = 40;
}

void create_buffer(Vector& databuffer, uint16_t image_width){
    Co_Ordinates A = {320,30};
    Co_Ordinates B = {30,600};
    Co_Ordinates C = {610,600};
    Color red = {255,0,0,255};
    Color green = {0,255,0,255};
    Color blue = {0,0,255,255};
    create_line(A ,B ,image_width ,databuffer, red);
    create_line(A ,C ,image_width ,databuffer, green);
    create_line(B ,C ,image_width ,databuffer, blue);
}

void create_line(Co_Ordinates A, Co_Ordinates B,uint16_t image_width, Vector& databuffer, Color color){
    for (float t=0.; t<=1.; t+=.001) {
        int x = std::round(A.x + (B.x - A.x)*t);
        int y = std::round(A.y + (B.y - A.y)*t);
        setPixel(&databuffer, image_width, x, y, color);
    }
}