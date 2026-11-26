#include "myarrfunc.h"           // В - 8

int range_min_val (const int *arrptr, size_t n, size_t k, size_t m, int *min_val)       // Ф-ия 1 - №3
{
    size_t i;

    if (arrptr == 0 || min_val == 0 || n == 0 || k > m || m >= n)
        return -1;

    *min_val = *(arrptr + k);

    for (i = k + 1; i <= m; i++)
    {
        if (*(arrptr + i) < *min_val)
            *min_val = *(arrptr + i);
    }

    return 0;

}



int range_min_max_diff (const int *arrptr, size_t n, size_t k, size_t m, int *diff) 
{
    int min_val;
    int max_val;
    size_t i;

    if (arrptr == 0 || diff == 0 || n == 0 || k > m || m >= n)
        return -1;

    min_val = *(arrptr + k);
    max_val = *(arrptr + k);

    for (i = k + 1; i <= m; i++)
    {
        if (*(arrptr + i) < min_val)
            min_val = *(arrptr + i);
        if (*(arrptr + i) > max_val)
            max_val = *(arrptr + i);
    }

    *diff = max_val - min_val;
    return 0;
}



int opr_indx (const int *arrptr, size_t n, int k,  size_t *indx)
{
    size_t i;
    int count = 0;

    if (arrptr == 0 || indx == 0 || n == 0)
     return -1;

    for (i = 0; i < n; i++)
    {
        if (*(arrptr + i) < k)
        {
            *(indx + count) = i;
            count++;
        }
    }
    
    if (count == 0)
        return -1;

    return count;
}

// Нужно перенаправление ввода / вывода