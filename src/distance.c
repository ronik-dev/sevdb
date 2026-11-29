#include "distance.h"
#include <math.h>
#include <string.h>

float get_euclidean_distance(int dimensions, const float v1[dimensions], const float v2[dimensions]){
    if (dimensions <= 0) return 0;
    if (v1 == NULL | v2 == NULL) return 0;
    float diff;
    float squared_sums = 0.0f;
    for(int i = 0; i < dimensions; i++){
        diff = v1[i]-v2[i];
        squared_sums += diff * diff;
    }
    return sqrtf(squared_sums);
}

float get_cosine_similarity(int dimensions, const float v1[dimensions], const float v2[dimensions]){
    if (dimensions <= 0) return 0;
    if (v1 == NULL || v2 == NULL) return 0;
    float v1v2 = 0.0f;
    float v1_squared = 0.0f;
    float v2_squared = 0.0f;
    for(int i = 0; i < dimensions; i++) {
        v1v2 += v1[i] * v2[i];
        v1_squared += v1[i] * v1[i];
        v2_squared += v2[i] * v2[i];
    }
    if(v1_squared == 0 || v2_squared == 0) return 0;
    return v1v2 / (sqrtf(v1_squared) * sqrtf(v2_squared));
}
