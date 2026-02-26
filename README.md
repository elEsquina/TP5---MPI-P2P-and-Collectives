**TP5 Answers**

**Exercise 1.4**
If `MPI_Finalize` is omitted, behavior is undefined. Many MPI implementations will leak resources, fail to flush pending communications, or hang at program end. Always call `MPI_Finalize` before exiting.
