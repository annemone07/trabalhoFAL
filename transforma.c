#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct{
    double x;
    double y;
} Point;

typedef struct{
    int x;
    int y;
} Pointi;

void freeImage(int **image, int currentHeight){
    for(int i=0; i<currentHeight; i++){
        free(image[i]);
    }
    free(image);

    return;
}

int main(int argCount, char* argVector[]){
    if(argCount<7){
        printf("not enough arguments\n");
        return -1;
    }

    FILE *startImage = fopen(argVector[1], "r");
    if(startImage==NULL) exit(-1);

    double **transfMatrix = malloc(2*sizeof(double*));
    if(transfMatrix==NULL){
        fclose(startImage);
        exit(-1);
    }
    for(int i=0; i<2; i++){
        transfMatrix[i]=malloc(2*sizeof(double));
        if(transfMatrix[i]==NULL){
            for(int j=0; j<i; j++){
                free(transfMatrix[j]);
            }
            free(transfMatrix);
            fclose(startImage);
            exit(-1);
        }
    }
    transfMatrix[0][0]=strtod(argVector[3], NULL);
    transfMatrix[0][1]=strtod(argVector[4], NULL);
    transfMatrix[1][0]=strtod(argVector[5], NULL);
    transfMatrix[1][1]=strtod(argVector[6], NULL);

    double det = transfMatrix[0][0]*transfMatrix[1][1]-(transfMatrix[0][1]*transfMatrix[1][0]);

    if((fabs(det))<0.000000001){
        printf("SINGULAR");
        fclose(startImage);
        for(int i=0; i<2; i++){
            free(transfMatrix[i]);
        }
        free(transfMatrix);
        return(2);
    }

    int width=0, height=0; 
    int maxGrey=0;
    fscanf(startImage, "P2\n");
    fscanf(startImage, "%d %d", &width, &height);
    fscanf(startImage, "%d", &maxGrey);

    int **image = malloc(height*sizeof(int*));
    if(image==NULL){
        fclose(startImage);
        exit(-1);
    }
    for(int i=0; i<height; i++){
        image[i]=malloc(width*sizeof(int));
        if(image[i]==NULL){
            for(int j=0; j<i; j++){
                free(image[j]);
            }
            free(image);
            for(int j=0; j<2; j++){
                free(transfMatrix[j]);
            }
            free(transfMatrix);
            fclose(startImage);
            exit(-1);
        }
    }

    for(int i=0; i<height; i++){
        for(int j=0; j<width; j++){
            fscanf(startImage, "%d", &(image[i][j]));
        }
    }
    fclose(startImage);

    Point center;
    center.x=(width-1)/2.0;
    center.y=(height-1)/2.0;

    int **outputImage = malloc(height*sizeof(int*));
    if(outputImage==NULL){
        freeImage(image, height);
        for(int j=0; j<2; j++){
            free(transfMatrix[j]);
        }
        free(transfMatrix);
        exit(-1);
    }
    for(int i=0; i<height; i++){
        outputImage[i] = malloc(width*sizeof(int));
        if(outputImage[i]==NULL){
            for(int j=0; j<i; j++){
                free(outputImage[j]);
            }
            free(outputImage);
            for(int j=0; j<height; j++){
                free(image[j]);
            }
            free(image);
            for(int j=0; j<2; j++){
                free(transfMatrix[j]);
            }
            free(transfMatrix);
            exit(-1);
        }
    }

    for(int i=0; i<height; i++){
        for(int j=0; j<width; j++){
            Point p, q;
            Pointi origem;
            
            p.x=j-center.x;
            p.y=center.y-i;

            q.x=(transfMatrix[1][1]*p.x - transfMatrix[0][1]*p.y)/det;
            q.y=(-transfMatrix[1][0]*p.x + transfMatrix[0][0]*p.y)/det;

            origem.x = (int)floor(q.x+center.x+0.5);
            origem.y = (int)floor(center.y-q.y+0.5);

            if(origem.x>=0 && origem.x<width && origem.y>=0 && origem.y<height){
                outputImage[i][j] = image[origem.y][origem.x];
            }
            else{
                outputImage[i][j]=0;
            }
        }
    }

    FILE* outFile = fopen(argVector[2], "w");
    if(outFile==NULL){
        for(int j=0; j<height; j++){
            free(outputImage[j]);
        }
        free(outputImage);
        for(int j=0; j<height; j++){
            free(image[j]);
        }
        free(image);
        for(int j=0; j<2; j++){
            free(transfMatrix[j]);
        }
        free(transfMatrix);
        exit(-1);
    }
    fprintf(outFile, "P2\n");
    fprintf(outFile, "%d %d\n", width, height);
    fprintf(outFile, "%d\n", maxGrey);
    for(int i=0; i<height; i++){
        for(int j=0; j<width; j++){
            fprintf(outFile, "%d ", outputImage[i][j]);
        }
        fprintf(outFile, "\n");
    }

    fclose(outFile);
    for(int j=0; j<height; j++){
        free(outputImage[j]);
    }
    free(outputImage);
    for(int j=0; j<height; j++){
        free(image[j]);
    }
    free(image);
    for(int j=0; j<2; j++){
        free(transfMatrix[j]);
    }
    free(transfMatrix);


    return 0;
}