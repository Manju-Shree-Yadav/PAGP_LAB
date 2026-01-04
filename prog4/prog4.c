#include <gd.h>
#include <stdio.h>
#include <omp.h>

int main(int argc, char *argv[]){
    
    omp_set_num_threads(4); 

    int tid, temp, red,green, blue, color, x,h,y,w;
    temp = red = green = blue = color = x = y = h = w = 0;
    
    if(argc!=3){
        printf("Insufficient arguments. Exiting...");
        exit(1);
    }
        
    char *input = argv[1];
    char *output = argv[2]; 
    
    FILE *fp = fopen(input, "r");
    gdImagePtr img = gdImageCreateFromPng(fp);
    
     w = gdImageSX(img); 
     h = gdImageSY(img); 
     printf("Width: %d, Height: %d\n",w,h);

    double t = omp_get_wtime();
    
    //schedule( [scheduling_type (guided/static/dynamic)], [number of iterations in each chunk] )
    #pragma omp parallel for private(y,color,red,blue,green) schedule(static,10) 
    /*schedule(static,50)*/ /* schedule(dynamic,50) */ /* schedule(guided, 50) */ 
    for(x = 0; x<w; x++)
        for(y = 0; y<h; y++){
            tid = omp_get_thread_num();
            
            color = gdImageGetPixel(img,x,y);
            red = gdImageRed(img,color); 
            blue = gdImageBlue(img,color); 
            green = gdImageGreen(img,color); 
            
            temp = (red+blue+green)/3;  
            
            
            if(tid==0)
            	color = gdImageColorAllocate(img, temp, 0, 0);
            else if(tid==1)
            	color = gdImageColorAllocate(img, 0, temp, 0);
            else if(tid==2)
	            color = gdImageColorAllocate(img, 0, 0, temp); 
            else 
   		        color = gdImageColorAllocate(img,temp, temp, temp); 
            gdImageSetPixel(img,x,y,color);
        }
    
    t = omp_get_wtime() - t;
    printf("Time Taken: %.4f\n",t);
    
    fp = fopen(output, "w");
    gdImagePng(img,fp); 
    fclose(fp);
    gdImageDestroy(img);
    
    return 0;
}
