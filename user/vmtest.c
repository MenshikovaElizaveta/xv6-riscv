#include "kernel/types.h"
#include "kernel/riscv.h"
#include "user/user.h"

#define PGSIZE 4096

volatile int global_var = 10;

int
main(void)
{
  volatile int stack_var = 20;
  volatile int *heap;

  printf("\nSTART\n");
  vmprint();

  printf("\nALLOCATE MEMORY\n");

  heap = malloc(4 * PGSIZE);

  if (heap == 0) {
    printf("malloc failed\n");
    exit(1);
  }

  for (int i = 0; i < 4 * PGSIZE / sizeof(int); i += PGSIZE / sizeof(int))
    heap[i] = i;

  vmprint();

  printf("\nCLEAR A AND D\n");

  vmclear((void *)&global_var, sizeof(global_var), PTE_A | PTE_D);
  vmclear((void *)&stack_var, sizeof(stack_var), PTE_A | PTE_D);
  vmclear((void *)heap, 4 * PGSIZE, PTE_A | PTE_D);

  vmprint();

  printf("\nCHECK AFTER CLEAR\n");

  printf("global: %d\n",
         vmcheck((void *)&global_var, sizeof(global_var), PTE_A | PTE_D));

  printf("stack: %d\n",
         vmcheck((void *)&stack_var, sizeof(stack_var), PTE_A | PTE_D));

  printf("heap: %d\n",
         vmcheck((void *)heap, 4 * PGSIZE, PTE_A | PTE_D));

  printf("\nREAD DATA\n");

  volatile int value;

  value = global_var;
  value = stack_var;

  for (int i = 0; i < 4 * PGSIZE / sizeof(int); i += PGSIZE / sizeof(int))
    value = heap[i];

  printf("value: %d\n", value);

  vmprint();

  printf("\nCHECK AFTER READ\n");

  printf("global A: %d\n",
         vmcheck((void *)&global_var, sizeof(global_var), PTE_A));

  printf("global D: %d\n",
         vmcheck((void *)&global_var, sizeof(global_var), PTE_D));

  printf("heap A: %d\n",
         vmcheck((void *)heap, 4 * PGSIZE, PTE_A));

  printf("heap D: %d\n",
         vmcheck((void *)heap, 4 * PGSIZE, PTE_D));

  printf("\nCLEAR A AND D AGAIN\n");

  vmclear((void *)&global_var, sizeof(global_var), PTE_A | PTE_D);
  vmclear((void *)&stack_var, sizeof(stack_var), PTE_A | PTE_D);
  vmclear((void *)heap, 4 * PGSIZE, PTE_A | PTE_D);

  printf("\nWRITE DATA\n");

  global_var = 100;
  stack_var = 200;

  for (int i = 0; i < 4 * PGSIZE / sizeof(int); i += PGSIZE / sizeof(int))
    heap[i] = 100 + i;

  vmprint();

  printf("\nCHECK AFTER WRITE\n");

  printf("global A: %d\n",
         vmcheck((void *)&global_var, sizeof(global_var), PTE_A));

  printf("global D: %d\n",
         vmcheck((void *)&global_var, sizeof(global_var), PTE_D));

  printf("stack A: %d\n",
         vmcheck((void *)&stack_var, sizeof(stack_var), PTE_A));

  printf("stack D: %d\n",
         vmcheck((void *)&stack_var, sizeof(stack_var), PTE_D));

  printf("heap A: %d\n",
         vmcheck((void *)heap, 4 * PGSIZE, PTE_A));

  printf("heap D: %d\n",
         vmcheck((void *)heap, 4 * PGSIZE, PTE_D));

  printf("\nFREE MEMORY\n");

  free((void *)heap);

  vmprint();

  exit(0);
}
