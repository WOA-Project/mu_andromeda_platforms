#define IRM_REGISTER(name) asm(name)
#define IRM_KEEP(value) asm volatile("" : "+r"(value))
#define IRM_CURRENT_MPIDR() ({ \
  UINT64 value; \
  asm volatile("mrs %0, mpidr_el1" : "=r"(value)); \
  value; \
})
#define IRM_SEND(value) asm volatile("msr icc_sgi1r_el1, %0" :: "r"(value) : "memory")
#define IRM_SYNC() asm volatile("dsb sy" ::: "memory")

#define IRM_PREPARE_BASE(mask, value) \
  SGI &= (mask); \
  SGI |= (value); \
  IRM_KEEP(SGI); \
  register UINT64 SgiBase IRM_REGISTER("x22") = SGI; \
  IRM_KEEP(SgiBase)

#define IRM_SEND_AFFINITY(value) \
  do { \
    register UINT64 Affinity IRM_REGISTER(IRM_TEMP_REGISTER) = (value); \
    IRM_KEEP(Affinity); \
    SGI = SgiBase | Affinity; \
    IRM_SEND(SGI); \
    IRM_SYNC(); \
  } while (0)
