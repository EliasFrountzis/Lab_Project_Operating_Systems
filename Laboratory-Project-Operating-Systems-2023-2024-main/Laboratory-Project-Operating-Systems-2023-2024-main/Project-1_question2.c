#include <stdio.h>
#include <sys/mman.h>
#include <stdlib.h>
#include <math.h>
#include <sys/time.h>
#include <unistd.h>
#include <sys/wait.h>
#define N 6

double f(double x)  // calculates the f=sin(cos(x))
{
  return sin(cos(x));
}


double get_wtime(void) 
{
  struct timeval t;
  gettimeofday(&t, NULL);
  return (double)t.tv_sec + (double)t.tv_usec * 1.0e-6;
}

void child(int i) // άλλαξε το στις ανάγκες τις άσκησης
{
	printf("I'm one of the children [i: %d,  pid: %d, ppid: %d]\n", i, getpid(), getppid());
	exit(1);
}


int main(int argc, char *argv[])
{
  double a = 0.0;
  double b = 1.0;
  unsigned long n = 24e7;  // or e8
  const double h = (b-a)/n;
  const double ref = 0.73864299803689018;
  const long tseed = 10;
  double res = 0;
  double t0, t1;

  if (argc == 2) 
  {
    n = atol(argv[1]);
  }

  srand48(tseed);

  t0 = get_wtime();
  for (unsigned long i = 0; i < n; i++) 
  {
    double xi;
    xi = drand48();
    res += f(xi);
  }

  res *= h;
  t1 = get_wtime();

  printf("Result=%.16f Error=%e Rel.Error=%e Time=%lf seconds\n", res, fabs(res-ref), fabs(res-ref)/ref, t1-t0);     // The final result is printed along with the absolute error, relative error, and the time taken for the computation
  // μέχρι εδώ εκτελείται η Monte Carlo integration
  // εδώ κάνω fork(), δηλαδή δημιουργώ τις διεργασίες
  

  printf("The number of children that will be used to solve the Monte Carlo integration is %d\n", N);     // we've chosen the number of children to be read like it's given as an example in the exercises heading 
  
  int i, tmp;
  for (i=0; i<Ν; i++)  // creates N child processes
  {
    if (fork() == 0) 
    {
        child(i); // each child processes executes the child function
    }
  }
  // That's the father, it waits for all the childs
  printf("I'm the father [pid: %d, ppid: %d]\n",getpid(),getppid());
  for(i=0; i<4; i++) 
  {
    wait(&tmp);
  }




  int *ptr = mmap ( NULL, N*sizeof(int),  PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, 0, 0 );      // creates a shared memory with mmap, with N * sizeof(int) bytes of memory

  if(ptr == MAP_FAILED)     // checks if the mapping was successful
  {
    printf("Mapping Failed\n");
    return 1;
  }

  // Fill the elements of the array
  for(int i=0; i<N; i++)
  {
    ptr[i] = i*10; // Βάζω τι ζητάει η άσκηση !!!!!!!!!!!!
  }
     
    // εδώ θα κάνει ο πατέρας που το άθροισμα του πινακα του αποτελέσματος και θα το εκτυπώσει
  // Print the elements of the array
  printf("The elements of the array => ");
  for(int i=0; i<N; i++)
     printf("[%d] ",ptr[i]);

  printf("\n");
  int err = munmap(ptr, 10*sizeof(int));            // unmaps the memory using munmap
  if(err != 0)              // checks if the unmapping was successful
  {
    printf("UnMapping Failed\n");
    return 1;
  }

  return 0;
}