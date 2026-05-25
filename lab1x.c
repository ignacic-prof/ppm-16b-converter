//Ignacio Carmichael ignacic lab1x.c




#include<X11/Xlib.h>
#include<X11/Xutil.h>
#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<string.h>
#include<assert.h>

int  main(int argc, char *argv[])
{
    Display			*Monitor;
    Window			ImageWindow;
    GC				ImageGC;
    XWindowAttributes  Atts;
    XImage			*Picture;
    FILE            *input;
    int 			ROWS,COLS,BYTES;
    char             header[70];
    unsigned char		*displaydata,*image;
    assert(argc == 2);

    /* Loading the image */
    input=fopen(argv[1],"rb");
    assert(input != NULL);

    int i=fscanf(input,"%s %d %d %d",header,&COLS,&ROWS,&BYTES);
    assert((i == 4) && ((strcmp(header, "P6") == 0) || (strcmp(header, "P5") == 0)) && (BYTES == 255));
    fgetc(input);


    int bytes_per_pixel=(strcmp(header, "P6") == 0)? 3:2;
    image=(unsigned char*)calloc(ROWS*COLS*bytes_per_pixel, 1);
    fread(image, 1, ROWS*COLS*bytes_per_pixel, input); //Reads the PPM image data
    fclose(input);


    // If the image is grayscaled
    if (strcmp(header, "P5")==0)
    {
        displaydata=(unsigned char*)calloc(ROWS*COLS*2, 1);
        for (int r=0; r<ROWS; r++)
        {
            for (int c=0; c<COLS; c++)
            {
                int old_img=image[r*COLS+c];
                unsigned short new_img=((old_img>>3)<<11) | ((old_img>>2)<<5) | (old_img>>3); //Converting to 16-bit format
                displaydata[2*(r*COLS+c)]=new_img & 0xFF;
                displaydata[2*(r*COLS+c)+1]=(new_img>>8) & 0xFF;
            }
        }
    }else if (strcmp(header, "P6") == 0){ //If the image has RGB channels
        displaydata=(unsigned char*)calloc(ROWS*COLS*2, 1);
        for (int r=0; r<ROWS; r++)
        {
            for (int c=0; c<COLS; c++) 
            {
                int addr=r*COLS+c;
                int byte_addr=3*addr;
                unsigned char red=image[byte_addr];//Isolates the individual channels
                unsigned char n_red=(red>>3);
                unsigned char green=image[byte_addr+1];
                unsigned char n_green=(green>>2);
                unsigned char blue=image[byte_addr+2];
                unsigned char n_blue=(blue>>3);
                unsigned short new_img=((n_red)<<11) | ((n_green)<<5) | (n_blue); //Merges the channels
                displaydata[2*addr]=new_img & 0xFF; //Splits the 16-bit pixel into two bytes and assigns them to the proper indexes
                displaydata[2*addr+1]=new_img>>8;
            }
        }
    }

    

    Monitor=XOpenDisplay(NULL);
    if (Monitor == NULL)
    {
    printf("Unable to open graphics display\n");
    exit(0);
    }

    ImageWindow=XCreateSimpleWindow(Monitor,RootWindow(Monitor,0),
        50,10,		/* x,y on screen */
        COLS,ROWS,	/* width, height */
        2, 		/* border width */
        BlackPixel(Monitor,0),
        WhitePixel(Monitor,0));

    ImageGC=XCreateGC(Monitor,ImageWindow,0,NULL);

    XMapWindow(Monitor,ImageWindow);
    XFlush(Monitor);
    while(1)
    {
    XGetWindowAttributes(Monitor,ImageWindow,&Atts);
    if (Atts.map_state == IsViewable /* 2 */)
        break;
    }

    Picture=XCreateImage(Monitor,DefaultVisual(Monitor,0),
            DefaultDepth(Monitor,0),
            ZPixmap,	/* format */
            0,		/* offset */
            displaydata,/* the data */
            COLS,ROWS,	/* size of the image data */
            16,		/* pixel quantum (8, 16 or 32) */
            0);		/* bytes per line (0 causes compute) */

    XPutImage(Monitor,ImageWindow,ImageGC,Picture,
            0,0,0,0,	/* src x,y and dest x,y offsets */
            COLS,ROWS);	/* size of the image data */

    XFlush(Monitor);
    sleep(7);
    XCloseDisplay(Monitor);


}
