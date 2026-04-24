#include "fractal_simd.h"
#include "palette.h"

#include <complex>
#include <cstring>

#include <immintrin.h> //AVX

extern int max_iteraciones;
extern std::complex<double> c;
 
void julia_simd(double x_min, double x_max, double y_min, double y_max, uint32_t width, uint32_t height, uint32_t *pixel_buffer){
    double dx = (x_max - x_min) / width;
    double dy = (y_max - y_min) / height;

    // Vector (x_min,x_min,x_min,x_min...) 8veces
    __m256 xmin = _mm256_set1_ps(x_min);
    __m256 ymax = _mm256_set1_ps(y_max);

    __m256 xscale = _mm256_set1_ps(dx); // (dx,dx,dx,dx...)
    __m256 yscale = _mm256_set1_ps(dy); // (dy,dy,dy,dy...)

    __m256 c_real = _mm256_set1_ps(c.real()); // (c.real(),c.real(),c.real(),c.real...)
    __m256 c_imag = _mm256_set1_ps(c.imag()); // (c.imag(),c.imag(),c.imag(),c.imag...)

    __m256 max_norma = _mm256_set1_ps(4.0f);

    __m256 one = _mm256_set1_ps(1.0f);

    for (int i = 0; i < width; i++)
    {
        for (int j = 0; j < height; j+=8)
        {
            // z = x+yi = (x,y)
            __m256 mx = _mm256_set1_ps(i); // (i,i,i,i...)
            __m256 my = _mm256_set_ps(j+7 ,j+6 ,j+5 ,j+4 ,j+3 ,j+2 ,j+1 ,j+0); // (j+7,j+6,j+5,j+4,j+3,j+2,j+1,j)
            
            __m256 cr = _mm256_add_ps(xmin, _mm256_mul_ps(mx, xscale)); // (x_min+i*dx,x_min+i*dx,x_min+i*dx,x_min+i*dx,x_min+i*dx,x_min+i*dx,x_min+i*dx,x_min+i*dx)

            __m256 ci = _mm256_sub_ps(ymax, _mm256_mul_ps(my, yscale)); // (y_max-j*dy,y_max-j*dy,y_max-j*dy,y_max-j*dy,y_max-j*dy,y_max-j*dy,y_max-j*dy,y_max-j*dy)
            
            //Verificar si los 8 complejos (cr, ci) estan acotados o no
            int iter = 1;
            __m256 nk = _mm256_set1_ps(iter);

            __m256 zr = cr;
            __m256 zi = ci;

            while (iter < max_iteraciones)
            {
                // Zn+1 = Zn^2 + c
                __m256 zr2 = _mm256_mul_ps(zr, zr); // zr = zr * zr
                __m256 zi2 = _mm256_mul_ps(zi, zi); // zi = zi * zi
                __m256 zrzi = _mm256_mul_ps(zr, zi); // zrzi = zr * zi

                zr = _mm256_add_ps(_mm256_sub_ps(zr2, zi2), c_real); // zr = zr2 - zi2
                zi = _mm256_add_ps(_mm256_add_ps(zrzi, zrzi), c_imag); // zi = 2*zrzi

                //Normas
                zr2 = _mm256_mul_ps(zr, zr); // zr = zr * zr
                zi2 = _mm256_mul_ps(zi, zi); // zi = zi * zi
                __m256 norma2 = _mm256_add_ps(zr2, zi2); // norma2 = zr2 + zi2

                // Si la norma 2<4.0f devuelve 0xFFFF0000, sino 0x000000FF
                __m256 mask =_mm256_cmp_ps(norma2, max_norma, _CMP_LE_OS); // norma2 <= max_norma

                nk =_mm256_add_ps(_mm256_and_ps(mask, one), nk); // Si la norma 2<4.0f devuelve 0xFFFF0000, sino 0x000000FF

                if (_mm256_testz_ps(mask, _mm256_set1_ps(-1)))
                {
                    break;
                }
                
                iter++;
            }
            float d[8];
            _mm256_storeu_ps(d, nk);
            for (int it = 0; it < 8; it++)
            {
                int index = (j+it) * width + i;

                if(index < width*height) {
                    if(d[it] < max_iteraciones){
                        int color_index = (int) d[it] % PALETTE_SIZE;
                        pixel_buffer[index] = color_ramp[color_index];
                    }
                    else{
                        pixel_buffer[index] = 0xFF000000; // Negro
                    }
                }
            }            
        }
    }

}
