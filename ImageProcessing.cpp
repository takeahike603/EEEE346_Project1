#include "ImageProcessing.h"
#include <iostream> // to use cout and cin
#include <cmath> // to use sqrt()

using namespace std;

// This is a reference function that copies the image from oData to rData.
// See how arrays are utilized.
void copyImage(int **oData, int **rData, int height, int width) {
  for (int j=0; j<height; j++) {
    for (int k=0; k<width; k++) {
      rData[j][k] = oData[j][k];
    }
  }
}

void imgNegation(int **oData, int **rData, int height, int width) {
  // TODO: write your code
  for(int i = 0; i < height; i++){ //iterate through each row of picture
    for(int j = 0; j < width; j++){//iterate through each column of picture
      rData[i][j] = 255 - oData[i][j]; //assign new image to inverse of current pixel
    }
  }
}

void thresholding(int **oData, int **rData, int height, int width) {
  // TODO: write your code
  for(int i = 0; i < height; i++)
  {
      for(int j = 0; j < width; j++)
      {
        if(oData[i][j] >= 128)
        {
          rData[i][j] = 255;
        }
        else
          rData[i][j] = 0;
      }
  }
}

void histogramStretching(int **oData, int **rData, int height, int width) {
  // TODO: write your code
  int min = oData[0][0];
  int max = oData[0][0];
  for(int i = 0; i < height; i++)
  {
      for(int j = 0; j < width; j++)
      {
        if(min > oData[i][j])
        {
          min = oData[i][j];
        }
        if(max < oData[i][j])
        {
          max = oData[i][j];
        }
      }
  }
  for(int i = 0; i < height; i++)
  {
      for(int j = 0; j < width; j++)
      {
        rData[i][j] = 255 * (oData[i][j] - min) / (max - min);

      }
  }
}

void medianFilter(int **oData, int **rData, int height, int width) {
  // TODO: write your code
  int surround[9]; //create an array to store values around target pixel
  for (int j = 0; j < width; j++) { //copy the top and bottom rows because we aren't using them in the median filter
    rData[0][j] = oData[0][j];
    rData[height-1][j] = oData[height-1][j];
}
for (int i = 0; i < height; i++) { //copy the left and right most columns
    rData[i][0] = oData[i][0];
    rData[i][width-1] = oData[i][width-1];
}
  for(int i = 1; i < height - 1; i++){ //iterate through each pixel as long as it isn't in the first or last rows or columns
    for(int j = 1; j < width - 1; j++){
      int m = 0;
      for(int k = i-1; k < i+2; k++){ //iterate through the rows surrounding target pixel
        for(int l = j-1; l < j+2; l++){ //iterate through the columns surrouding target pixel
          surround[m++] = oData[k][l]; //store values
        }
      }
      int swaps; //bubble sort variables
      int temp;
      do{ //sort pixels around target pixel
        swaps = 0;
        for(int n = 0; n < 8; n++){
          if(surround[n]>surround[n+1]){
            swaps++;
            temp = surround[n];
            surround[n]=surround[n+1];
            surround[n+1]=temp;
          }
        }
      }while(swaps != 0);
      rData[i][j] = surround[4]; //assign median pixel to target pixel
    }
  }
}

void edgeDetect(int **oData, int **rData, int height, int width) {
  // X-direction filter
  int Fx[3][3] = {{-1, 0, 1}, 
                  {-2, 0, 2},
                  {-1, 0, 1}};
  
  // Y-direction filter
  int Fy[3][3] = {{ 1,  2,  1}, 
                  { 0,  0,  0},
                  {-1, -2, -1}};

  // TODO: write your code
  for(int i = 0; i < height; i++)
  {
      for(int j = 0; j < width; j++)
      {
        rData[i][j] = oData[i][j]; // transfers all original values to rData so that the unadjusted edges are filled.
      }
  }
  int Gx = 0;
  int Gy = 0;
  int value = 0;

  int counterX = 0;// use to get values from the 3x3 Fx matrix because if we use the one for the oData it will try to access out of range
  int counterY = 0;// use to get values from the 3x3 Fy matrix because if we use the one for the oData it will try to access out of range
  for(int i = 1; i < height-1; i++)
  {
    for(int j = 1; j < width-1; j++)
    {
      for(int n = i-1; n < i+2; n++){// loop through 3x3 around the value needing adjustment
        counterX = n-i+1;// only loops through 0-3 
        
        
        for(int m = j-1; m < j+2; m++)// loop through 3x3 around the value needing adjustment
        {
            counterY = m-j+1; // only loops through 0-3
            Gx += Fx[counterX][counterY]*oData[n][m];
            Gy += Fy[counterX][counterY]*oData[n][m];
          
        }
      } 
      value = int(sqrt((Gx*Gx)+(Gy*Gy))); // calculate replacement value
      Gx = 0;// reset values
      Gy = 0;// reset value

      if(value >= 255)
      {
        rData[i][j] = 255;
      }
      else
        rData[i][j] = value;
    }
  }
}
