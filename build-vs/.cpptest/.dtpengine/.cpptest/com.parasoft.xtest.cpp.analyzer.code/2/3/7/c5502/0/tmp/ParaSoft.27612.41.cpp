#define CPPTEST_PRINT(a, b) a #b=b
#define CPPTEST_PRINT_RESULT(a, b, v) a #b=v

#ifdef __STDC__
CPPTEST_PRINT(cpptest_define, __STDC__)
#endif
#ifdef __STDC_VERSION__
CPPTEST_PRINT(cpptest_define, __STDC_VERSION__)
#endif
#ifdef __cplusplus
CPPTEST_PRINT(cpptest_define, __cplusplus)
#endif
#ifdef _WIN32
CPPTEST_PRINT(cpptest_define, _WIN32)
#endif
#ifdef _MSC_VER
CPPTEST_PRINT(cpptest_define, _MSC_VER)
#endif
#ifdef __CYGWIN__
CPPTEST_PRINT(cpptest_define, __CYGWIN__)
#endif
#ifdef __CYGWIN32__
CPPTEST_PRINT(cpptest_define, __CYGWIN32__)
#endif
#ifdef __EXTENSIONS__
CPPTEST_PRINT(cpptest_define, __EXTENSIONS__)
#endif
#ifdef _XOPEN_SOURCE
CPPTEST_PRINT(cpptest_define, _XOPEN_SOURCE)
#endif
#ifdef __OPTIMIZE__
CPPTEST_PRINT(cpptest_define, __OPTIMIZE__)
#endif
#ifdef _ATL_VER
CPPTEST_PRINT(cpptest_define, _ATL_VER)
#endif
#ifdef _CHAR_UNSIGNED
CPPTEST_PRINT(cpptest_define, _CHAR_UNSIGNED)
#endif
#ifdef __CLR_VER
CPPTEST_PRINT(cpptest_define, __CLR_VER)
#endif
#ifdef __cplusplus_cli
CPPTEST_PRINT(cpptest_define, __cplusplus_cli)
#endif
#ifdef _CPPLIB_VER
CPPTEST_PRINT(cpptest_define, _CPPLIB_VER)
#endif
#ifdef _CPPRTTI
CPPTEST_PRINT(cpptest_define, _CPPRTTI)
#endif
#ifdef _CPPUNWIND
CPPTEST_PRINT(cpptest_define, _CPPUNWIND)
#endif
#ifdef _DEBUG
CPPTEST_PRINT(cpptest_define, _DEBUG)
#endif
#ifdef _DLL
CPPTEST_PRINT(cpptest_define, _DLL)
#endif
#ifdef _INTEGRAL_MAX_BITS
CPPTEST_PRINT(cpptest_define, _INTEGRAL_MAX_BITS)
#endif
#ifdef _M_ALPHA
CPPTEST_PRINT(cpptest_define, _M_ALPHA)
#endif
#ifdef _M_CEE
CPPTEST_PRINT(cpptest_define, _M_CEE)
#endif
#ifdef _M_CEE_PURE
CPPTEST_PRINT(cpptest_define, _M_CEE_PURE)
#endif
#ifdef _M_CEE_SAFE
CPPTEST_PRINT(cpptest_define, _M_CEE_SAFE)
#endif
#ifdef _M_IX86
CPPTEST_PRINT(cpptest_define, _M_IX86)
#endif
#ifdef _M_IA64
CPPTEST_PRINT(cpptest_define, _M_IA64)
#endif
#ifdef _M_IX86_FP
CPPTEST_PRINT(cpptest_define, _M_IX86_FP)
#endif
#ifdef _M_MPPC
CPPTEST_PRINT(cpptest_define, _M_MPPC)
#endif
#ifdef _M_MRX000
CPPTEST_PRINT(cpptest_define, _M_MRX000)
#endif
#ifdef _M_PPC
CPPTEST_PRINT(cpptest_define, _M_PPC)
#endif
#ifdef _M_X64
CPPTEST_PRINT(cpptest_define, _M_X64)
#endif
#ifdef _MANAGED
CPPTEST_PRINT(cpptest_define, _MANAGED)
#endif
#ifdef _MFC_VER
CPPTEST_PRINT(cpptest_define, _MFC_VER)
#endif
#ifdef _MSC_EXTENSIONS
CPPTEST_PRINT(cpptest_define, _MSC_EXTENSIONS)
#endif
#ifdef __MSVC_RUNTIME_CHECKS
CPPTEST_PRINT(cpptest_define, __MSVC_RUNTIME_CHECKS)
#endif
#ifdef _MT
CPPTEST_PRINT(cpptest_define, _MT)
#endif
#ifdef _NATIVE_WCHAR_T_DEFINED
CPPTEST_PRINT(cpptest_define, _NATIVE_WCHAR_T_DEFINED)
#endif
#ifdef _OPENMP
CPPTEST_PRINT(cpptest_define, _OPENMP)
#endif
#ifdef _VC_NODEFAULTLIB
CPPTEST_PRINT(cpptest_define, _VC_NODEFAULTLIB)
#endif
#ifdef _WCHAR_T_DEFINED
CPPTEST_PRINT(cpptest_define, _WCHAR_T_DEFINED)
#endif
#ifdef _WIN64
CPPTEST_PRINT(cpptest_define, _WIN64)
#endif
#ifdef _Wp64
CPPTEST_PRINT(cpptest_define, _Wp64)
#endif
#ifdef __PLACEMENT_DELETE
CPPTEST_PRINT(cpptest_define, __PLACEMENT_DELETE)
#endif
#ifdef _M_AMD64
CPPTEST_PRINT(cpptest_define, _M_AMD64)
#endif
#ifdef _MSC_BUILD
CPPTEST_PRINT(cpptest_define, _MSC_BUILD)
#endif
#ifdef _MSC_FULL_VER
CPPTEST_PRINT(cpptest_define, _MSC_FULL_VER)
#endif
#ifdef __ARRAYNEW
CPPTEST_PRINT(cpptest_define, __ARRAYNEW)
#endif
#ifdef _BOOL
CPPTEST_PRINT(cpptest_define, _BOOL)
#endif
#ifdef __BUILTIN_VA_ARG_INCR
CPPTEST_PRINT(cpptest_define, __BUILTIN_VA_ARG_INCR)
#endif
#ifdef __sun
CPPTEST_PRINT(cpptest_define, __sun)
#endif
#ifdef sun
CPPTEST_PRINT(cpptest_define, sun)
#endif
#ifdef __SUNPRO_CC
CPPTEST_PRINT(cpptest_define, __SUNPRO_CC)
#endif
#ifdef __SUNPRO_CC_COMPAT
CPPTEST_PRINT(cpptest_define, __SUNPRO_CC_COMPAT)
#endif
#ifdef __SUN_PREFETCH
CPPTEST_PRINT(cpptest_define, __SUN_PREFETCH)
#endif
#ifdef SVR4
CPPTEST_PRINT(cpptest_define, SVR4)
#endif
#ifdef __unix
CPPTEST_PRINT(cpptest_define, __unix)
#endif
#ifdef unix
CPPTEST_PRINT(cpptest_define, unix)
#endif
#ifdef __sparc
CPPTEST_PRINT(cpptest_define, __sparc)
#endif
#ifdef sparc
CPPTEST_PRINT(cpptest_define, sparc)
#endif
#ifdef __i386
CPPTEST_PRINT(cpptest_define, __i386)
#endif
#ifdef i386
CPPTEST_PRINT(cpptest_define, i386)
#endif
#ifdef _WCHAR_T
CPPTEST_PRINT(cpptest_define, _WCHAR_T)
#endif
#ifdef __VEC__
CPPTEST_PRINT(cpptest_define, __VEC__)
#endif
#ifdef __EXCEPTIONS
CPPTEST_PRINT(cpptest_define, __EXCEPTIONS)
#endif
#ifdef __CHAR_UNSIGNED__
CPPTEST_PRINT(cpptest_define, __CHAR_UNSIGNED__)
#endif
#ifdef __BIG_ENDIAN__
CPPTEST_PRINT(cpptest_define, __BIG_ENDIAN__)
#endif
#ifdef __ARRAY_OPERATORS
CPPTEST_PRINT(cpptest_define, __ARRAY_OPERATORS)
#endif
#ifdef __PRAGMA_REDEFINE_EXTNAME
CPPTEST_PRINT(cpptest_define, __PRAGMA_REDEFINE_EXTNAME)
#endif
#ifdef __bool
CPPTEST_PRINT(cpptest_define, __bool)
#endif
#ifdef __DCC__
CPPTEST_PRINT(cpptest_define, __DCC__)
#endif
#ifdef __DCPLUSPLUS__
CPPTEST_PRINT(cpptest_define, __DCPLUSPLUS__)
#endif
#ifdef _DIAB_TOOL
CPPTEST_PRINT(cpptest_define, _DIAB_TOOL)
#endif
#ifdef __EABI__
CPPTEST_PRINT(cpptest_define, __EABI__)
#endif
#ifdef __ETOA__
CPPTEST_PRINT(cpptest_define, __ETOA__)
#endif
#ifdef __ETOA_IMPLICIT_USING_STD
CPPTEST_PRINT(cpptest_define, __ETOA_IMPLICIT_USING_STD)
#endif
#ifdef __ETOA_NAMESPACES
CPPTEST_PRINT(cpptest_define, __ETOA_NAMESPACES)
#endif
#ifdef __hardfp
CPPTEST_PRINT(cpptest_define, __hardfp)
#endif
#ifdef __LITTLE_ENDIAN__
CPPTEST_PRINT(cpptest_define, __LITTLE_ENDIAN__)
#endif
#ifdef __LDBL__
CPPTEST_PRINT(cpptest_define, __LDBL__)
#endif
#ifdef __nofp
CPPTEST_PRINT(cpptest_define, __nofp)
#endif
#ifdef __RTTI
CPPTEST_PRINT(cpptest_define, __RTTI)
#endif
#ifdef __SIGNED_CHARS__
CPPTEST_PRINT(cpptest_define, __SIGNED_CHARS__)
#endif
#ifdef __softfp
CPPTEST_PRINT(cpptest_define, __softfp)
#endif
#ifdef __STRICT_ANSI__
CPPTEST_PRINT(cpptest_define, __STRICT_ANSI__)
#endif
#ifdef __VERSION__
CPPTEST_PRINT(cpptest_define, __VERSION__)
#endif
#ifdef __VERSION_NUMBER__
CPPTEST_PRINT(cpptest_define, __VERSION_NUMBER__)
#endif
#ifdef __wchar_t
CPPTEST_PRINT(cpptest_define, __wchar_t)
#endif
#ifdef __arm
CPPTEST_PRINT(cpptest_define, __arm)
#endif
#ifdef __THUMB__
CPPTEST_PRINT(cpptest_define, __THUMB__)
#endif
#ifdef __ace
CPPTEST_PRINT(cpptest_define, __ace)
#endif
#ifdef __coldfire
CPPTEST_PRINT(cpptest_define, __coldfire)
#endif
#ifdef m68k
CPPTEST_PRINT(cpptest_define, m68k)
#endif
#ifdef mc68k
CPPTEST_PRINT(cpptest_define, mc68k)
#endif
#ifdef __m68k
CPPTEST_PRINT(cpptest_define, __m68k)
#endif
#ifdef __mips
CPPTEST_PRINT(cpptest_define, __mips)
#endif
#ifdef __mips__
CPPTEST_PRINT(cpptest_define, __mips__)
#endif
#ifdef __mips16
CPPTEST_PRINT(cpptest_define, __mips16)
#endif
#ifdef __mips16__
CPPTEST_PRINT(cpptest_define, __mips16__)
#endif
#ifdef __ppc
CPPTEST_PRINT(cpptest_define, __ppc)
#endif
#ifdef __sh
CPPTEST_PRINT(cpptest_define, __sh)
#endif
#ifdef __sparclite
CPPTEST_PRINT(cpptest_define, __sparclite)
#endif
#ifdef __arm__
CPPTEST_PRINT(cpptest_define, __arm__)
#endif
#ifdef __ARMCC_VERSION
CPPTEST_PRINT(cpptest_define, __ARMCC_VERSION)
#endif
#ifdef __ARM_NEON__
CPPTEST_PRINT(cpptest_define, __ARM_NEON__)
#endif
#ifdef __APCS_ADSABI
CPPTEST_PRINT(cpptest_define, __APCS_ADSABI)
#endif
#ifdef __APCS_INTERWORK
CPPTEST_PRINT(cpptest_define, __APCS_INTERWORK)
#endif
#ifdef __APCS_ROPI
CPPTEST_PRINT(cpptest_define, __APCS_ROPI)
#endif
#ifdef __APCS_RWPI
CPPTEST_PRINT(cpptest_define, __APCS_RWPI)
#endif
#ifdef __APCS_FPIC
CPPTEST_PRINT(cpptest_define, __APCS_FPIC)
#endif
#ifdef __BIG_ENDIAN
CPPTEST_PRINT(cpptest_define, __BIG_ENDIAN)
#endif
#ifdef __CC_ARM
CPPTEST_PRINT(cpptest_define, __CC_ARM)
#endif
#ifdef __DATE__
CPPTEST_PRINT(cpptest_define, __DATE__)
#endif
#ifdef __EDG__
CPPTEST_PRINT(cpptest_define, __EDG__)
#endif
#ifdef __EDG_IMPLICIT_USING_STD
CPPTEST_PRINT(cpptest_define, __EDG_IMPLICIT_USING_STD)
#endif
#ifdef __EDG_VERSION__
CPPTEST_PRINT(cpptest_define, __EDG_VERSION__)
#endif
#ifdef __FEATURE_SIGNED_CHAR
CPPTEST_PRINT(cpptest_define, __FEATURE_SIGNED_CHAR)
#endif
#ifdef __FP_FAST
CPPTEST_PRINT(cpptest_define, __FP_FAST)
#endif
#ifdef __FP_FENV_EXCEPTIONS
CPPTEST_PRINT(cpptest_define, __FP_FENV_EXCEPTIONS)
#endif
#ifdef __FP_FENV_ROUNDING
CPPTEST_PRINT(cpptest_define, __FP_FENV_ROUNDING)
#endif
#ifdef __FP_IEEE
CPPTEST_PRINT(cpptest_define, __FP_IEEE)
#endif
#ifdef __FP_INEXACT_EXCEPTION
CPPTEST_PRINT(cpptest_define, __FP_INEXACT_EXCEPTION)
#endif
#ifdef __GNUC__
CPPTEST_PRINT(cpptest_define, __GNUC__)
#endif
#ifdef __GNUC_MINOR__
CPPTEST_PRINT(cpptest_define, __GNUC_MINOR__)
#endif
#ifdef __GNUG__
CPPTEST_PRINT(cpptest_define, __GNUG__)
#endif
#ifdef __IMPLICIT_INCLUDE
CPPTEST_PRINT(cpptest_define, __IMPLICIT_INCLUDE)
#endif
#ifdef __INTMAX_TYPE__
CPPTEST_PRINT(cpptest_define, __INTMAX_TYPE__)
#endif
#ifdef __MODULE__
CPPTEST_PRINT(cpptest_define, __MODULE__)
#endif
#ifdef __MULTIFILE
CPPTEST_PRINT(cpptest_define, __MULTIFILE)
#endif
#ifdef __NO_INLINE__
CPPTEST_PRINT(cpptest_define, __NO_INLINE__)
#endif
#ifdef __OPTIMISE_LEVEL
CPPTEST_PRINT(cpptest_define, __OPTIMISE_LEVEL)
#endif
#ifdef __OPTIMISE_SPACE
CPPTEST_PRINT(cpptest_define, __OPTIMISE_SPACE)
#endif
#ifdef __OPTIMISE_TIME
CPPTEST_PRINT(cpptest_define, __OPTIMISE_TIME)
#endif
#ifdef __OPTIMIZE_SIZE__
CPPTEST_PRINT(cpptest_define, __OPTIMIZE_SIZE__)
#endif
#ifdef __sizeof_int
CPPTEST_PRINT(cpptest_define, __sizeof_int)
#endif
#ifdef __sizeof_long
CPPTEST_PRINT(cpptest_define, __sizeof_long)
#endif
#ifdef __sizeof_ptr
CPPTEST_PRINT(cpptest_define, __sizeof_ptr)
#endif
#ifdef __SOFTFP__
CPPTEST_PRINT(cpptest_define, __SOFTFP__)
#endif
#ifdef __TARGET_ARCH_ARM
CPPTEST_PRINT(cpptest_define, __TARGET_ARCH_ARM)
#endif
#ifdef __TARGET_ARCH_THUMB
CPPTEST_PRINT(cpptest_define, __TARGET_ARCH_THUMB)
#endif
#ifdef __TARGET_FEATURE_DOUBLEWORD
CPPTEST_PRINT(cpptest_define, __TARGET_FEATURE_DOUBLEWORD)
#endif
#ifdef __TARGET_FEATURE_DSPMUL
CPPTEST_PRINT(cpptest_define, __TARGET_FEATURE_DSPMUL)
#endif
#ifdef __TARGET_FEATURE_MULTIPLY
CPPTEST_PRINT(cpptest_define, __TARGET_FEATURE_MULTIPLY)
#endif
#ifdef __TARGET_FEATURE_DIVIDE
CPPTEST_PRINT(cpptest_define, __TARGET_FEATURE_DIVIDE)
#endif
#ifdef __TARGET_FEATURE_MULTIPROCESSING
CPPTEST_PRINT(cpptest_define, __TARGET_FEATURE_MULTIPROCESSING)
#endif
#ifdef __TARGET_FEATURE_NEON
CPPTEST_PRINT(cpptest_define, __TARGET_FEATURE_NEON)
#endif
#ifdef __TARGET_FEATURE_THUMB
CPPTEST_PRINT(cpptest_define, __TARGET_FEATURE_THUMB)
#endif
#ifdef __TARGET_FPU_NONE
CPPTEST_PRINT(cpptest_define, __TARGET_FPU_NONE)
#endif
#ifdef __TARGET_FPU_VFP
CPPTEST_PRINT(cpptest_define, __TARGET_FPU_VFP)
#endif
#ifdef __TARGET_FPU_SOFTVFP
CPPTEST_PRINT(cpptest_define, __TARGET_FPU_SOFTVFP)
#endif
#ifdef __TARGET_FPU_SOFTVFP_VFPV2
CPPTEST_PRINT(cpptest_define, __TARGET_FPU_SOFTVFP_VFPV2)
#endif
#ifdef __TARGET_FPU_SOFTVFP_VFPV3
CPPTEST_PRINT(cpptest_define, __TARGET_FPU_SOFTVFP_VFPV3)
#endif
#ifdef __TARGET_PROFILE_A
CPPTEST_PRINT(cpptest_define, __TARGET_PROFILE_A)
#endif
#ifdef __TARGET_PROFILE_R
CPPTEST_PRINT(cpptest_define, __TARGET_PROFILE_R)
#endif
#ifdef __TARGET_PROFILE_M
CPPTEST_PRINT(cpptest_define, __TARGET_PROFILE_M)
#endif
#ifdef __thumb__
CPPTEST_PRINT(cpptest_define, __thumb__)
#endif
#ifdef __WINNT_TYPE__
CPPTEST_PRINT(cpptest_define, __WINNT_TYPE__)
#endif
#ifdef __CFRONT_LIKE
CPPTEST_PRINT(cpptest_define, __CFRONT_LIKE)
#endif
#ifdef __thumb
CPPTEST_PRINT(cpptest_define, __thumb)
#endif
#ifdef __APCS_NOSWST
CPPTEST_PRINT(cpptest_define, __APCS_NOSWST)
#endif
#ifdef __APCS_REENT
CPPTEST_PRINT(cpptest_define, __APCS_REENT)
#endif
#ifdef __APCS_32
CPPTEST_PRINT(cpptest_define, __APCS_32)
#endif
#ifdef __APCS_NOFP
CPPTEST_PRINT(cpptest_define, __APCS_NOFP)
#endif
#ifdef __APCS_FPREGARGS
CPPTEST_PRINT(cpptest_define, __APCS_FPREGARGS)
#endif
#ifdef __DIALECT_FUSSY
CPPTEST_PRINT(cpptest_define, __DIALECT_FUSSY)
#endif
#ifdef __DIALECT_PCC
CPPTEST_PRINT(cpptest_define, __DIALECT_PCC)
#endif
#ifdef __TARGET_FEATURE_HALFWORD
CPPTEST_PRINT(cpptest_define, __TARGET_FEATURE_HALFWORD)
#endif
#ifdef __CLK_TCK
CPPTEST_PRINT(cpptest_define, __CLK_TCK)
#endif
#ifdef _ICC
CPPTEST_PRINT(cpptest_define, _ICC)
#endif
#ifdef __CC_NORCROFT
CPPTEST_PRINT(cpptest_define, __CC_NORCROFT)
#endif
#ifdef __CORE__
CPPTEST_PRINT(cpptest_define, __CORE__)
#endif
#ifdef __FULL_DEBUG__
CPPTEST_PRINT(cpptest_define, __FULL_DEBUG__)
#endif
#ifdef __ICC_VERSION_NUMBER__
CPPTEST_PRINT(cpptest_define, __ICC_VERSION_NUMBER__)
#endif
#ifdef __ICC_VERSION_STRING__
CPPTEST_PRINT(cpptest_define, __ICC_VERSION_STRING__)
#endif
#ifdef __SIGNED_CHAR__
CPPTEST_PRINT(cpptest_define, __SIGNED_CHAR__)
#endif
#ifdef __TI_COMPILER_VERSION__
CPPTEST_PRINT(cpptest_define, __TI_COMPILER_VERSION__)
#endif
#ifdef __TMS320C28XX__
CPPTEST_PRINT(cpptest_define, __TMS320C28XX__)
#endif
#ifdef _dsp
CPPTEST_PRINT(cpptest_define, _dsp)
#endif
#ifdef _TMS320C25
CPPTEST_PRINT(cpptest_define, _TMS320C25)
#endif
#ifdef _TMS320C50
CPPTEST_PRINT(cpptest_define, _TMS320C50)
#endif
#ifdef _TMS320C2XX
CPPTEST_PRINT(cpptest_define, _TMS320C2XX)
#endif
#ifdef _INLINE
CPPTEST_PRINT(cpptest_define, _INLINE)
#endif
#ifdef __LARGE_MODEL__
CPPTEST_PRINT(cpptest_define, __LARGE_MODEL__)
#endif
#ifdef __TMS320C28XX_FPU32__
CPPTEST_PRINT(cpptest_define, __TMS320C28XX_FPU32__)
#endif
#ifdef __TMS320C28XX_FPU64__
CPPTEST_PRINT(cpptest_define, __TMS320C28XX_FPU64__)
#endif
#ifdef _TI_C6X_TESLA
CPPTEST_PRINT(cpptest_define, _TI_C6X_TESLA)
#endif
#ifdef _TMS320C6200
CPPTEST_PRINT(cpptest_define, _TMS320C6200)
#endif
#ifdef _TMS320C6400
CPPTEST_PRINT(cpptest_define, _TMS320C6400)
#endif
#ifdef _TMS320C6400_PLUS
CPPTEST_PRINT(cpptest_define, _TMS320C6400_PLUS)
#endif
#ifdef _TMS320C6600
CPPTEST_PRINT(cpptest_define, _TMS320C6600)
#endif
#ifdef _TMS320C6700
CPPTEST_PRINT(cpptest_define, _TMS320C6700)
#endif
#ifdef _TMS320C6740
CPPTEST_PRINT(cpptest_define, _TMS320C6740)
#endif
#ifdef _TMS320C6700_PLUS
CPPTEST_PRINT(cpptest_define, _TMS320C6700_PLUS)
#endif
#ifdef _BIG_ENDIAN
CPPTEST_PRINT(cpptest_define, _BIG_ENDIAN)
#endif
#ifdef _LITTLE_ENDIAN
CPPTEST_PRINT(cpptest_define, _LITTLE_ENDIAN)
#endif
#ifdef __MSP430X461X__
CPPTEST_PRINT(cpptest_define, __MSP430X461X__)
#endif
#ifdef __LARGE_CODE_MODEL__
CPPTEST_PRINT(cpptest_define, __LARGE_CODE_MODEL__)
#endif
#ifdef __LARGE_DATA_MODEL__
CPPTEST_PRINT(cpptest_define, __LARGE_DATA_MODEL__)
#endif
#ifdef __signed_chars__
CPPTEST_PRINT(cpptest_define, __signed_chars__)
#endif
#ifdef __unsigned_chars__
CPPTEST_PRINT(cpptest_define, __unsigned_chars__)
#endif
#ifdef _C_MODE
CPPTEST_PRINT(cpptest_define, _C_MODE)
#endif
#ifdef _FAR_MODE
CPPTEST_PRINT(cpptest_define, _FAR_MODE)
#endif
#ifdef __TI_32BIT_LONG__
CPPTEST_PRINT(cpptest_define, __TI_32BIT_LONG__)
#endif
#ifdef __TI_40BIT_LONG__
CPPTEST_PRINT(cpptest_define, __TI_40BIT_LONG__)
#endif
#ifdef __TI_EABI__
CPPTEST_PRINT(cpptest_define, __TI_EABI__)
#endif
#ifdef __TI_GNU_ATTIBUTE_SUPPORT__
CPPTEST_PRINT(cpptest_define, __TI_GNU_ATTIBUTE_SUPPORT__)
#endif
#ifdef __TI_STRICT_ANSI_MODE__
CPPTEST_PRINT(cpptest_define, __TI_STRICT_ANSI_MODE__)
#endif
#ifdef _SH
CPPTEST_PRINT(cpptest_define, _SH)
#endif
#ifdef _SH1
CPPTEST_PRINT(cpptest_define, _SH1)
#endif
#ifdef _SH2
CPPTEST_PRINT(cpptest_define, _SH2)
#endif
#ifdef _SH2E
CPPTEST_PRINT(cpptest_define, _SH2E)
#endif
#ifdef _SH2A
CPPTEST_PRINT(cpptest_define, _SH2A)
#endif
#ifdef _SH2AFPU
CPPTEST_PRINT(cpptest_define, _SH2AFPU)
#endif
#ifdef _SH2DSP
CPPTEST_PRINT(cpptest_define, _SH2DSP)
#endif
#ifdef _SH3
CPPTEST_PRINT(cpptest_define, _SH3)
#endif
#ifdef _SH3DSP
CPPTEST_PRINT(cpptest_define, _SH3DSP)
#endif
#ifdef _SH4
CPPTEST_PRINT(cpptest_define, _SH4)
#endif
#ifdef _SH4A
CPPTEST_PRINT(cpptest_define, _SH4A)
#endif
#ifdef _SH4ALDSP
CPPTEST_PRINT(cpptest_define, _SH4ALDSP)
#endif
#ifdef _DSPC
CPPTEST_PRINT(cpptest_define, _DSPC)
#endif
#ifdef __AUTO_ENUM
CPPTEST_PRINT(cpptest_define, __AUTO_ENUM)
#endif
#ifdef __BIG
CPPTEST_PRINT(cpptest_define, __BIG)
#endif
#ifdef __BITLEFT
CPPTEST_PRINT(cpptest_define, __BITLEFT)
#endif
#ifdef __BITRIGHT
CPPTEST_PRINT(cpptest_define, __BITRIGHT)
#endif
#ifdef __CCRX__
CPPTEST_PRINT(cpptest_define, __CCRX__)
#endif
#ifdef __DBL4
CPPTEST_PRINT(cpptest_define, __DBL4)
#endif
#ifdef __DBL8
CPPTEST_PRINT(cpptest_define, __DBL8)
#endif
#ifdef __DOFF
CPPTEST_PRINT(cpptest_define, __DOFF)
#endif
#ifdef __DON
CPPTEST_PRINT(cpptest_define, __DON)
#endif
#ifdef __FPU
CPPTEST_PRINT(cpptest_define, __FPU)
#endif
#ifdef __FUNCTION_LIB
CPPTEST_PRINT(cpptest_define, __FUNCTION_LIB)
#endif
#ifdef __INT_SHORT
CPPTEST_PRINT(cpptest_define, __INT_SHORT)
#endif
#ifdef __INTRINSIC_LIB
CPPTEST_PRINT(cpptest_define, __INTRINSIC_LIB)
#endif
#ifdef __LIT
CPPTEST_PRINT(cpptest_define, __LIT)
#endif
#ifdef __PIC
CPPTEST_PRINT(cpptest_define, __PIC)
#endif
#ifdef __PID
CPPTEST_PRINT(cpptest_define, __PID)
#endif
#ifdef __RENESAS__
CPPTEST_PRINT(cpptest_define, __RENESAS__)
#endif
#ifdef __RENESAS_VERSION__
CPPTEST_PRINT(cpptest_define, __RENESAS_VERSION__)
#endif
#ifdef __RON
CPPTEST_PRINT(cpptest_define, __RON)
#endif
#ifdef __ROZ
CPPTEST_PRINT(cpptest_define, __ROZ)
#endif
#ifdef __RX
CPPTEST_PRINT(cpptest_define, __RX)
#endif
#ifdef __RX200
CPPTEST_PRINT(cpptest_define, __RX200)
#endif
#ifdef __RX600
CPPTEST_PRINT(cpptest_define, __RX600)
#endif
#ifdef __RXV1
CPPTEST_PRINT(cpptest_define, __RXV1)
#endif
#ifdef __RXV2
CPPTEST_PRINT(cpptest_define, __RXV2)
#endif
#ifdef __SBIT
CPPTEST_PRINT(cpptest_define, __SBIT)
#endif
#ifdef __SCHAR
CPPTEST_PRINT(cpptest_define, __SCHAR)
#endif
#ifdef __UBIT
CPPTEST_PRINT(cpptest_define, __UBIT)
#endif
#ifdef __UCHAR
CPPTEST_PRINT(cpptest_define, __UCHAR)
#endif
#ifdef _16_BITS_
CPPTEST_PRINT(cpptest_define, _16_BITS_)
#endif
#ifdef _24_BITS_
CPPTEST_PRINT(cpptest_define, _24_BITS_)
#endif
#ifdef _ARCHITECTURE_
CPPTEST_PRINT(cpptest_define, _ARCHITECTURE_)
#endif
#ifdef _C196_
CPPTEST_PRINT(cpptest_define, _C196_)
#endif
#ifdef _DEBUG_
CPPTEST_PRINT(cpptest_define, _DEBUG_)
#endif
#ifdef _DIAGNOSTIC_
CPPTEST_PRINT(cpptest_define, _DIAGNOSTIC_)
#endif
#ifdef _FAR_CODE_
CPPTEST_PRINT(cpptest_define, _FAR_CODE_)
#endif
#ifdef _FAR_CONST_
CPPTEST_PRINT(cpptest_define, _FAR_CONST_)
#endif
#ifdef _FAR_DATA_
CPPTEST_PRINT(cpptest_define, _FAR_DATA_)
#endif
#ifdef _FUNCS_H_
CPPTEST_PRINT(cpptest_define, _FUNCS_H_)
#endif
#ifdef _HAS_PTS_
CPPTEST_PRINT(cpptest_define, _HAS_PTS_)
#endif
#ifdef _OMF96_VERSION_
CPPTEST_PRINT(cpptest_define, _OMF96_VERSION_)
#endif
#ifdef _OPTIMIZE_
CPPTEST_PRINT(cpptest_define, _OPTIMIZE_)
#endif
#ifdef _REGISTERS_
CPPTEST_PRINT(cpptest_define, _REGISTERS_)
#endif
#ifdef _SIGNEDCHAR_
CPPTEST_PRINT(cpptest_define, _SIGNEDCHAR_)
#endif
#ifdef _SFR_H_
CPPTEST_PRINT(cpptest_define, _SFR_H_)
#endif
#ifdef __CTC__
CPPTEST_PRINT(cpptest_define, __CTC__)
#endif
#ifdef __CPU__
CPPTEST_PRINT(cpptest_define, __CPU__)
#endif
#ifdef __DOUBLE_FP__
CPPTEST_PRINT(cpptest_define, __DOUBLE_FP__)
#endif
#ifdef __DSPC__
CPPTEST_PRINT(cpptest_define, __DSPC__)
#endif
#ifdef __DSPC_VERSION__
CPPTEST_PRINT(cpptest_define, __DSPC_VERSION__)
#endif
#ifdef __SINGLE_FP__
CPPTEST_PRINT(cpptest_define, __SINGLE_FP__)
#endif
#ifdef __STDC_HOSTED__
CPPTEST_PRINT(cpptest_define, __STDC_HOSTED__)
#endif
#ifdef __PRECISE_LIB_FP__
CPPTEST_PRINT(cpptest_define, __PRECISE_LIB_FP__)
#endif
#ifdef __TASKING__
CPPTEST_PRINT(cpptest_define, __TASKING__)
#endif
#ifdef __CPTC__
CPPTEST_PRINT(cpptest_define, __CPTC__)
#endif
#ifdef __SHORT_BIT__
CPPTEST_PRINT(cpptest_define, __SHORT_BIT__)
#endif
#ifdef __INT_BIT__
CPPTEST_PRINT(cpptest_define, __INT_BIT__)
#endif
#ifdef __LONG_BIT__
CPPTEST_PRINT(cpptest_define, __LONG_BIT__)
#endif
#ifdef __LLONG_BIT__
CPPTEST_PRINT(cpptest_define, __LLONG_BIT__)
#endif
#ifdef __PTRDIFF_BIT__
CPPTEST_PRINT(cpptest_define, __PTRDIFF_BIT__)
#endif
#ifdef __SIZE_BIT__
CPPTEST_PRINT(cpptest_define, __SIZE_BIT__)
#endif
#ifdef __WCHAR_BIT__
CPPTEST_PRINT(cpptest_define, __WCHAR_BIT__)
#endif
#ifdef __INTPTR_BIT__
CPPTEST_PRINT(cpptest_define, __INTPTR_BIT__)
#endif
#ifdef __CORE_TC18__
CPPTEST_PRINT(cpptest_define, __CORE_TC18__)
#endif
#ifdef __CPUT_TC49X__
CPPTEST_PRINT(cpptest_define, __CPUT_TC49X__)
#endif
#ifdef __ACCUM_BIT__
CPPTEST_PRINT(cpptest_define, __ACCUM_BIT__)
#endif
#ifdef __ACCUM_INT_BIT__
CPPTEST_PRINT(cpptest_define, __ACCUM_INT_BIT__)
#endif
#ifdef __ATOMIC_INT_LOCK_FREE__
CPPTEST_PRINT(cpptest_define, __ATOMIC_INT_LOCK_FREE__)
#endif
#ifdef __ATOMIC_LONG_LOCK_FREE__
CPPTEST_PRINT(cpptest_define, __ATOMIC_LONG_LOCK_FREE__)
#endif
#ifdef __FRACT_BIT__
CPPTEST_PRINT(cpptest_define, __FRACT_BIT__)
#endif
#ifdef __LACCUM_BIT__
CPPTEST_PRINT(cpptest_define, __LACCUM_BIT__)
#endif
#ifdef __LACCUM_INT_BIT__
CPPTEST_PRINT(cpptest_define, __LACCUM_INT_BIT__)
#endif
#ifdef __LFRACT_BIT__
CPPTEST_PRINT(cpptest_define, __LFRACT_BIT__)
#endif
#ifdef __SACCUM_BIT__
CPPTEST_PRINT(cpptest_define, __SACCUM_BIT__)
#endif
#ifdef __SACCUM_INT_BIT__
CPPTEST_PRINT(cpptest_define, __SACCUM_INT_BIT__)
#endif
#ifdef __SFRACT_BIT__
CPPTEST_PRINT(cpptest_define, __SFRACT_BIT__)
#endif
#ifdef __C30ELF
CPPTEST_PRINT(cpptest_define, __C30ELF)
#endif
#ifdef __C30ELF__
CPPTEST_PRINT(cpptest_define, __C30ELF__)
#endif
#ifdef __dsPIC30ELF
CPPTEST_PRINT(cpptest_define, __dsPIC30ELF)
#endif
#ifdef __dsPIC30ELF__
CPPTEST_PRINT(cpptest_define, __dsPIC30ELF__)
#endif
#ifdef __dsPIC30F__
CPPTEST_PRINT(cpptest_define, __dsPIC30F__)
#endif
#ifdef __dsPIC30F2010__
CPPTEST_PRINT(cpptest_define, __dsPIC30F2010__)
#endif
#ifdef __dsPIC33F__
CPPTEST_PRINT(cpptest_define, __dsPIC33F__)
#endif
#ifdef __dsPIC33FJ06GS101__
CPPTEST_PRINT(cpptest_define, __dsPIC33FJ06GS101__)
#endif
#ifdef __HAS_DSP__
CPPTEST_PRINT(cpptest_define, __HAS_DSP__)
#endif
#ifdef __HAS_EEDATA__
CPPTEST_PRINT(cpptest_define, __HAS_EEDATA__)
#endif
#ifdef __HAS_DMA__
CPPTEST_PRINT(cpptest_define, __HAS_DMA__)
#endif
#ifdef __HAS_CODEGUARD__
CPPTEST_PRINT(cpptest_define, __HAS_CODEGUARD__)
#endif
#ifdef __HAS_PMP__
CPPTEST_PRINT(cpptest_define, __HAS_PMP__)
#endif
#ifdef __HAS_PMP_ENHANCED__
CPPTEST_PRINT(cpptest_define, __HAS_PMP_ENHANCED__)
#endif
#ifdef __HAS_EDS__
CPPTEST_PRINT(cpptest_define, __HAS_EDS__)
#endif
#ifdef __C30
CPPTEST_PRINT(cpptest_define, __C30)
#endif
#ifdef __CHAR_BIT__
CPPTEST_PRINT(cpptest_define, __CHAR_BIT__)
#endif
#ifdef dsPIC30
CPPTEST_PRINT(cpptest_define, dsPIC30)
#endif
#ifdef C30
CPPTEST_PRINT(cpptest_define, C30)
#endif
#ifdef __UINTMAX_TYPE__
CPPTEST_PRINT(cpptest_define, __UINTMAX_TYPE__)
#endif
#ifdef __C30COFF
CPPTEST_PRINT(cpptest_define, __C30COFF)
#endif
#ifdef __BUILTIN_ITTYPE
CPPTEST_PRINT(cpptest_define, __BUILTIN_ITTYPE)
#endif
#ifdef C30COFF
CPPTEST_PRINT(cpptest_define, C30COFF)
#endif
#ifdef dsPIC30COFF
CPPTEST_PRINT(cpptest_define, dsPIC30COFF)
#endif
#ifdef __C30_VERSION__
CPPTEST_PRINT(cpptest_define, __C30_VERSION__)
#endif
#ifdef __dsPIC30COFF__
CPPTEST_PRINT(cpptest_define, __dsPIC30COFF__)
#endif
#ifdef __C30COFF__
CPPTEST_PRINT(cpptest_define, __C30COFF__)
#endif
#ifdef __dsPIC30__
CPPTEST_PRINT(cpptest_define, __dsPIC30__)
#endif
#ifdef __C30__
CPPTEST_PRINT(cpptest_define, __C30__)
#endif
#ifdef __INTMAX_MAX__
CPPTEST_PRINT(cpptest_define, __INTMAX_MAX__)
#endif
#ifdef __dsPIC30COFF
CPPTEST_PRINT(cpptest_define, __dsPIC30COFF)
#endif
#ifdef __dsPIC30
CPPTEST_PRINT(cpptest_define, __dsPIC30)
#endif
#ifdef __ICCSTM8__
CPPTEST_PRINT(cpptest_define, __ICCSTM8__)
#endif
#ifdef __STM8__
CPPTEST_PRINT(cpptest_define, __STM8__)
#endif
#ifdef __BUILD_NUMBER__
CPPTEST_PRINT(cpptest_define, __BUILD_NUMBER__)
#endif
#ifdef __CODE_MODEL__
CPPTEST_PRINT(cpptest_define, __CODE_MODEL__)
#endif
#ifdef __DATA_MODEL__
CPPTEST_PRINT(cpptest_define, __DATA_MODEL__)
#endif
#ifdef __embedded_cplusplus
CPPTEST_PRINT(cpptest_define, __embedded_cplusplus)
#endif
#ifdef __iar_extended_embedded_cplusplus
CPPTEST_PRINT(cpptest_define, __iar_extended_embedded_cplusplus)
#endif
#ifdef __IAR_SYSTEMS_ICC__
CPPTEST_PRINT(cpptest_define, __IAR_SYSTEMS_ICC__)
#endif
#ifdef __SUBVERSION__
CPPTEST_PRINT(cpptest_define, __SUBVERSION__)
#endif
#ifdef __VER__
CPPTEST_PRINT(cpptest_define, __VER__)
#endif
#ifdef __EDG_ABI_CHANGES_FOR_ARRAY_NEW_AND_DELETE
CPPTEST_PRINT(cpptest_define, __EDG_ABI_CHANGES_FOR_ARRAY_NEW_AND_DELETE)
#endif
#ifdef __EDG_ABI_CHANGES_FOR_PLACEMENT_DELETE
CPPTEST_PRINT(cpptest_define, __EDG_ABI_CHANGES_FOR_PLACEMENT_DELETE)
#endif
#ifdef __EDG_ABI_CHANGES_FOR_RTTI
CPPTEST_PRINT(cpptest_define, __EDG_ABI_CHANGES_FOR_RTTI)
#endif
#ifdef __EDG_ABI_COMPATIBILITY_VERSION
CPPTEST_PRINT(cpptest_define, __EDG_ABI_COMPATIBILITY_VERSION)
#endif
#ifdef __EDG_ANSIC
CPPTEST_PRINT(cpptest_define, __EDG_ANSIC)
#endif
#ifdef __EDG_BSD
CPPTEST_PRINT(cpptest_define, __EDG_BSD)
#endif
#ifdef __EDG_CPP0X_IL_EXTENSIONS_SUPPORTED
CPPTEST_PRINT(cpptest_define, __EDG_CPP0X_IL_EXTENSIONS_SUPPORTED)
#endif
#ifdef __EDG_DELTA_TYPE
CPPTEST_PRINT(cpptest_define, __EDG_DELTA_TYPE)
#endif
#ifdef __EDG_IA64_ABI
CPPTEST_PRINT(cpptest_define, __EDG_IA64_ABI)
#endif
#ifdef __EDG_IA64_ABI_USE_INT_STATIC_INIT_GUARD
CPPTEST_PRINT(cpptest_define, __EDG_IA64_ABI_USE_INT_STATIC_INIT_GUARD)
#endif
#ifdef __EDG_IA64_ABI_USE_VARIANT_ARRAY_COOKIES
CPPTEST_PRINT(cpptest_define, __EDG_IA64_ABI_USE_VARIANT_ARRAY_COOKIES)
#endif
#ifdef __EDG_IA64_ABI_VARIANT_CTORS_AND_DTORS_RETURN_THIS
CPPTEST_PRINT(cpptest_define, __EDG_IA64_ABI_VARIANT_CTORS_AND_DTORS_RETURN_THIS)
#endif
#ifdef __EDG_IA64_VTABLE_ENTRY_TYPE
CPPTEST_PRINT(cpptest_define, __EDG_IA64_VTABLE_ENTRY_TYPE)
#endif
#ifdef __EDG_LOWER_VARIABLE_LENGTH_ARRAYS
CPPTEST_PRINT(cpptest_define, __EDG_LOWER_VARIABLE_LENGTH_ARRAYS)
#endif
#ifdef __EDG_PTRDIFF_TYPE__
CPPTEST_PRINT(cpptest_define, __EDG_PTRDIFF_TYPE__)
#endif
#ifdef __EDG_SIZE_TYPE__
CPPTEST_PRINT(cpptest_define, __EDG_SIZE_TYPE__)
#endif
#ifdef __EDG_SYSV
CPPTEST_PRINT(cpptest_define, __EDG_SYSV)
#endif
#ifdef __EDG_TYPE_TRAITS_ENABLED
CPPTEST_PRINT(cpptest_define, __EDG_TYPE_TRAITS_ENABLED)
#endif
#ifdef __EDG_VIRTUAL_FUNCTION_INDEX_TYPE
CPPTEST_PRINT(cpptest_define, __EDG_VIRTUAL_FUNCTION_INDEX_TYPE)
#endif
#ifdef __IAR_COMPILERBASE__
CPPTEST_PRINT(cpptest_define, __IAR_COMPILERBASE__)
#endif
#ifdef __SMALL_CODE_MODEL__
CPPTEST_PRINT(cpptest_define, __SMALL_CODE_MODEL__)
#endif
#ifdef __SMALL_DATA_MODEL__
CPPTEST_PRINT(cpptest_define, __SMALL_DATA_MODEL__)
#endif
#ifdef __BOOL
CPPTEST_PRINT(cpptest_define, __BOOL)
#endif
#ifdef __BOOL_TYPE__
CPPTEST_PRINT(cpptest_define, __BOOL_TYPE__)
#endif
#ifdef __C99_BOOL__
CPPTEST_PRINT(cpptest_define, __C99_BOOL__)
#endif
#ifdef __CHAR_ALIGN__
CPPTEST_PRINT(cpptest_define, __CHAR_ALIGN__)
#endif
#ifdef __CHAR_BITS__
CPPTEST_PRINT(cpptest_define, __CHAR_BITS__)
#endif
#ifdef __CHAR_MAX__
CPPTEST_PRINT(cpptest_define, __CHAR_MAX__)
#endif
#ifdef __CHAR_MIN__
CPPTEST_PRINT(cpptest_define, __CHAR_MIN__)
#endif
#ifdef __CHAR_SIZE__
CPPTEST_PRINT(cpptest_define, __CHAR_SIZE__)
#endif
#ifdef __DOUBLE_ALIGN__
CPPTEST_PRINT(cpptest_define, __DOUBLE_ALIGN__)
#endif
#ifdef __DOUBLE_SIZE__
CPPTEST_PRINT(cpptest_define, __DOUBLE_SIZE__)
#endif
#ifdef __FLOAT_ALIGN__
CPPTEST_PRINT(cpptest_define, __FLOAT_ALIGN__)
#endif
#ifdef __FLOAT_SIZE__
CPPTEST_PRINT(cpptest_define, __FLOAT_SIZE__)
#endif
#ifdef __HAS_LOCATED_DECLARATION__
CPPTEST_PRINT(cpptest_define, __HAS_LOCATED_DECLARATION__)
#endif
#ifdef __HAS_LOCATED_WITH_INIT__
CPPTEST_PRINT(cpptest_define, __HAS_LOCATED_WITH_INIT__)
#endif
#ifdef __HAS_WEAK__
CPPTEST_PRINT(cpptest_define, __HAS_WEAK__)
#endif
#ifdef __INT_ALIGN__
CPPTEST_PRINT(cpptest_define, __INT_ALIGN__)
#endif
#ifdef __INT_FAST16_SIZE_PREFIX__
CPPTEST_PRINT(cpptest_define, __INT_FAST16_SIZE_PREFIX__)
#endif
#ifdef __INT_FAST16_T_MAX__
CPPTEST_PRINT(cpptest_define, __INT_FAST16_T_MAX__)
#endif
#ifdef __INT_FAST16_T_MIN__
CPPTEST_PRINT(cpptest_define, __INT_FAST16_T_MIN__)
#endif
#ifdef __INT_FAST16_T_TYPE__
CPPTEST_PRINT(cpptest_define, __INT_FAST16_T_TYPE__)
#endif
#ifdef __INT_FAST32_SIZE_PREFIX__
CPPTEST_PRINT(cpptest_define, __INT_FAST32_SIZE_PREFIX__)
#endif
#ifdef __INT_FAST32_T_MAX__
CPPTEST_PRINT(cpptest_define, __INT_FAST32_T_MAX__)
#endif
#ifdef __INT_FAST32_T_MIN__
CPPTEST_PRINT(cpptest_define, __INT_FAST32_T_MIN__)
#endif
#ifdef __INT_FAST32_T_TYPE__
CPPTEST_PRINT(cpptest_define, __INT_FAST32_T_TYPE__)
#endif
#ifdef __INT_FAST8_SIZE_PREFIX__
CPPTEST_PRINT(cpptest_define, __INT_FAST8_SIZE_PREFIX__)
#endif
#ifdef __INT_FAST8_T_MAX__
CPPTEST_PRINT(cpptest_define, __INT_FAST8_T_MAX__)
#endif
#ifdef __INT_FAST8_T_MIN__
CPPTEST_PRINT(cpptest_define, __INT_FAST8_T_MIN__)
#endif
#ifdef __INT_FAST8_T_TYPE__
CPPTEST_PRINT(cpptest_define, __INT_FAST8_T_TYPE__)
#endif
#ifdef __INT_LEAST16_SIZE_PREFIX__
CPPTEST_PRINT(cpptest_define, __INT_LEAST16_SIZE_PREFIX__)
#endif
#ifdef __INT_LEAST16_T_MAX__
CPPTEST_PRINT(cpptest_define, __INT_LEAST16_T_MAX__)
#endif
#ifdef __INT_LEAST16_T_MIN__
CPPTEST_PRINT(cpptest_define, __INT_LEAST16_T_MIN__)
#endif
#ifdef __INT_LEAST16_T_TYPE__
CPPTEST_PRINT(cpptest_define, __INT_LEAST16_T_TYPE__)
#endif
#ifdef __INT_LEAST32_SIZE_PREFIX__
CPPTEST_PRINT(cpptest_define, __INT_LEAST32_SIZE_PREFIX__)
#endif
#ifdef __INT_LEAST32_T_MAX__
CPPTEST_PRINT(cpptest_define, __INT_LEAST32_T_MAX__)
#endif
#ifdef __INT_LEAST32_T_MIN__
CPPTEST_PRINT(cpptest_define, __INT_LEAST32_T_MIN__)
#endif
#ifdef __INT_LEAST32_T_TYPE__
CPPTEST_PRINT(cpptest_define, __INT_LEAST32_T_TYPE__)
#endif
#ifdef __INT_LEAST8_SIZE_PREFIX__
CPPTEST_PRINT(cpptest_define, __INT_LEAST8_SIZE_PREFIX__)
#endif
#ifdef __INT_LEAST8_T_MAX__
CPPTEST_PRINT(cpptest_define, __INT_LEAST8_T_MAX__)
#endif
#ifdef __INT_LEAST8_T_MIN__
CPPTEST_PRINT(cpptest_define, __INT_LEAST8_T_MIN__)
#endif
#ifdef __INT_LEAST8_T_TYPE__
CPPTEST_PRINT(cpptest_define, __INT_LEAST8_T_TYPE__)
#endif
#ifdef __INT_SIZE__
CPPTEST_PRINT(cpptest_define, __INT_SIZE__)
#endif
#ifdef __INT16_C_SUFFIX__
CPPTEST_PRINT(cpptest_define, __INT16_C_SUFFIX__)
#endif
#ifdef __INT16_SIZE_PREFIX__
CPPTEST_PRINT(cpptest_define, __INT16_SIZE_PREFIX__)
#endif
#ifdef __INT16_T_MAX__
CPPTEST_PRINT(cpptest_define, __INT16_T_MAX__)
#endif
#ifdef __INT16_T_MIN__
CPPTEST_PRINT(cpptest_define, __INT16_T_MIN__)
#endif
#ifdef __INT16_T_TYPE__
CPPTEST_PRINT(cpptest_define, __INT16_T_TYPE__)
#endif
#ifdef __INT32_C_SUFFIX__
CPPTEST_PRINT(cpptest_define, __INT32_C_SUFFIX__)
#endif
#ifdef __INT32_SIZE_PREFIX__
CPPTEST_PRINT(cpptest_define, __INT32_SIZE_PREFIX__)
#endif
#ifdef __INT32_T_MAX__
CPPTEST_PRINT(cpptest_define, __INT32_T_MAX__)
#endif
#ifdef __INT32_T_MIN__
CPPTEST_PRINT(cpptest_define, __INT32_T_MIN__)
#endif
#ifdef __INT32_T_TYPE__
CPPTEST_PRINT(cpptest_define, __INT32_T_TYPE__)
#endif
#ifdef __INT8_C_SUFFIX__
CPPTEST_PRINT(cpptest_define, __INT8_C_SUFFIX__)
#endif
#ifdef __INT8_SIZE_PREFIX__
CPPTEST_PRINT(cpptest_define, __INT8_SIZE_PREFIX__)
#endif
#ifdef __INT8_T_MAX__
CPPTEST_PRINT(cpptest_define, __INT8_T_MAX__)
#endif
#ifdef __INT8_T_MIN__
CPPTEST_PRINT(cpptest_define, __INT8_T_MIN__)
#endif
#ifdef __INT8_T_TYPE__
CPPTEST_PRINT(cpptest_define, __INT8_T_TYPE__)
#endif
#ifdef __INTMAX_C_SUFFIX__
CPPTEST_PRINT(cpptest_define, __INTMAX_C_SUFFIX__)
#endif
#ifdef __INTMAX_SIZE_PREFIX__
CPPTEST_PRINT(cpptest_define, __INTMAX_SIZE_PREFIX__)
#endif
#ifdef __INTMAX_T_MAX__
CPPTEST_PRINT(cpptest_define, __INTMAX_T_MAX__)
#endif
#ifdef __INTMAX_T_MIN__
CPPTEST_PRINT(cpptest_define, __INTMAX_T_MIN__)
#endif
#ifdef __INTMAX_T_TYPE__
CPPTEST_PRINT(cpptest_define, __INTMAX_T_TYPE__)
#endif
#ifdef __INTPTR_SIZE_PREFIX__
CPPTEST_PRINT(cpptest_define, __INTPTR_SIZE_PREFIX__)
#endif
#ifdef __INTPTR_T_MAX__
CPPTEST_PRINT(cpptest_define, __INTPTR_T_MAX__)
#endif
#ifdef __INTPTR_T_MIN__
CPPTEST_PRINT(cpptest_define, __INTPTR_T_MIN__)
#endif
#ifdef __INTPTR_T_TYPE__
CPPTEST_PRINT(cpptest_define, __INTPTR_T_TYPE__)
#endif
#ifdef __JMP_BUF_ELEMENT_TYPE__
CPPTEST_PRINT(cpptest_define, __JMP_BUF_ELEMENT_TYPE__)
#endif
#ifdef __JMP_BUF_NUM_ELEMENTS__
CPPTEST_PRINT(cpptest_define, __JMP_BUF_NUM_ELEMENTS__)
#endif
#ifdef __LONG_ALIGN__
CPPTEST_PRINT(cpptest_define, __LONG_ALIGN__)
#endif
#ifdef __LONG_DOUBLE_ALIGN__
CPPTEST_PRINT(cpptest_define, __LONG_DOUBLE_ALIGN__)
#endif
#ifdef __LONG_DOUBLE_SIZE__
CPPTEST_PRINT(cpptest_define, __LONG_DOUBLE_SIZE__)
#endif
#ifdef __LONG_LONG_ALIGN__
CPPTEST_PRINT(cpptest_define, __LONG_LONG_ALIGN__)
#endif
#ifdef __LONG_LONG_SIZE__
CPPTEST_PRINT(cpptest_define, __LONG_LONG_SIZE__)
#endif
#ifdef __LONG_SIZE__
CPPTEST_PRINT(cpptest_define, __LONG_SIZE__)
#endif
#ifdef __MEDIUM_CODE_MODEL__
CPPTEST_PRINT(cpptest_define, __MEDIUM_CODE_MODEL__)
#endif
#ifdef __MEDIUM_DATA_MODEL__
CPPTEST_PRINT(cpptest_define, __MEDIUM_DATA_MODEL__)
#endif
#ifdef __MULTIPLE_HEAPS__
CPPTEST_PRINT(cpptest_define, __MULTIPLE_HEAPS__)
#endif
#ifdef __MULTIPLE_INHERITANCE__
CPPTEST_PRINT(cpptest_define, __MULTIPLE_INHERITANCE__)
#endif
#ifdef __NAN_HAS_HIGH_MANTISSA_BIT_SET__
CPPTEST_PRINT(cpptest_define, __NAN_HAS_HIGH_MANTISSA_BIT_SET__)
#endif
#ifdef __PLAIN_INT_BITFIELD_IS_SIGNED__
CPPTEST_PRINT(cpptest_define, __PLAIN_INT_BITFIELD_IS_SIGNED__)
#endif
#ifdef __PTRDIFF_T_MAX__
CPPTEST_PRINT(cpptest_define, __PTRDIFF_T_MAX__)
#endif
#ifdef __PTRDIFF_T_MIN__
CPPTEST_PRINT(cpptest_define, __PTRDIFF_T_MIN__)
#endif
#ifdef __PTRDIFF_T_TYPE__
CPPTEST_PRINT(cpptest_define, __PTRDIFF_T_TYPE__)
#endif
#ifdef __SHORT_ALIGN__
CPPTEST_PRINT(cpptest_define, __SHORT_ALIGN__)
#endif
#ifdef __SHORT_SIZE__
CPPTEST_PRINT(cpptest_define, __SHORT_SIZE__)
#endif
#ifdef __SIGNED_CHAR_MAX__
CPPTEST_PRINT(cpptest_define, __SIGNED_CHAR_MAX__)
#endif
#ifdef __SIGNED_CHAR_MIN__
CPPTEST_PRINT(cpptest_define, __SIGNED_CHAR_MIN__)
#endif
#ifdef __SIGNED_INT_MAX__
CPPTEST_PRINT(cpptest_define, __SIGNED_INT_MAX__)
#endif
#ifdef __SIGNED_INT_MIN__
CPPTEST_PRINT(cpptest_define, __SIGNED_INT_MIN__)
#endif
#ifdef __SIGNED_LONG_LONG_MAX__
CPPTEST_PRINT(cpptest_define, __SIGNED_LONG_LONG_MAX__)
#endif
#ifdef __SIGNED_LONG_LONG_MIN__
CPPTEST_PRINT(cpptest_define, __SIGNED_LONG_LONG_MIN__)
#endif
#ifdef __SIGNED_LONG_MAX__
CPPTEST_PRINT(cpptest_define, __SIGNED_LONG_MAX__)
#endif
#ifdef __SIGNED_LONG_MIN__
CPPTEST_PRINT(cpptest_define, __SIGNED_LONG_MIN__)
#endif
#ifdef __SIGNED_SHORT_MAX__
CPPTEST_PRINT(cpptest_define, __SIGNED_SHORT_MAX__)
#endif
#ifdef __SIGNED_SHORT_MIN__
CPPTEST_PRINT(cpptest_define, __SIGNED_SHORT_MIN__)
#endif
#ifdef __SIZE_T_MAX__
CPPTEST_PRINT(cpptest_define, __SIZE_T_MAX__)
#endif
#ifdef __SIZE_T_TYPE__
CPPTEST_PRINT(cpptest_define, __SIZE_T_TYPE__)
#endif
#ifdef __SUBNORMAL_FLOATING_POINTS__
CPPTEST_PRINT(cpptest_define, __SUBNORMAL_FLOATING_POINTS__)
#endif
#ifdef __TID__
CPPTEST_PRINT(cpptest_define, __TID__)
#endif
#ifdef __UINT_FAST16_T_MAX__
CPPTEST_PRINT(cpptest_define, __UINT_FAST16_T_MAX__)
#endif
#ifdef __UINT_FAST16_T_TYPE__
CPPTEST_PRINT(cpptest_define, __UINT_FAST16_T_TYPE__)
#endif
#ifdef __UINT_FAST32_T_MAX__
CPPTEST_PRINT(cpptest_define, __UINT_FAST32_T_MAX__)
#endif
#ifdef __UINT_FAST32_T_TYPE__
CPPTEST_PRINT(cpptest_define, __UINT_FAST32_T_TYPE__)
#endif
#ifdef __UINT_FAST8_T_MAX__
CPPTEST_PRINT(cpptest_define, __UINT_FAST8_T_MAX__)
#endif
#ifdef __UINT_FAST8_T_TYPE__
CPPTEST_PRINT(cpptest_define, __UINT_FAST8_T_TYPE__)
#endif
#ifdef __UINT_LEAST16_T_MAX__
CPPTEST_PRINT(cpptest_define, __UINT_LEAST16_T_MAX__)
#endif
#ifdef __UINT_LEAST16_T_TYPE__
CPPTEST_PRINT(cpptest_define, __UINT_LEAST16_T_TYPE__)
#endif
#ifdef __UINT_LEAST32_T_MAX__
CPPTEST_PRINT(cpptest_define, __UINT_LEAST32_T_MAX__)
#endif
#ifdef __UINT_LEAST32_T_TYPE__
CPPTEST_PRINT(cpptest_define, __UINT_LEAST32_T_TYPE__)
#endif
#ifdef __UINT_LEAST8_T_MAX__
CPPTEST_PRINT(cpptest_define, __UINT_LEAST8_T_MAX__)
#endif
#ifdef __UINT_LEAST8_T_TYPE__
CPPTEST_PRINT(cpptest_define, __UINT_LEAST8_T_TYPE__)
#endif
#ifdef __UINT16_C_SUFFIX__
CPPTEST_PRINT(cpptest_define, __UINT16_C_SUFFIX__)
#endif
#ifdef __UINT16_T_MAX__
CPPTEST_PRINT(cpptest_define, __UINT16_T_MAX__)
#endif
#ifdef __UINT16_T_TYPE__
CPPTEST_PRINT(cpptest_define, __UINT16_T_TYPE__)
#endif
#ifdef __UINT32_C_SUFFIX__
CPPTEST_PRINT(cpptest_define, __UINT32_C_SUFFIX__)
#endif
#ifdef __UINT32_T_MAX__
CPPTEST_PRINT(cpptest_define, __UINT32_T_MAX__)
#endif
#ifdef __UINT32_T_TYPE__
CPPTEST_PRINT(cpptest_define, __UINT32_T_TYPE__)
#endif
#ifdef __UINT8_C_SUFFIX__
CPPTEST_PRINT(cpptest_define, __UINT8_C_SUFFIX__)
#endif
#ifdef __UINT8_T_MAX__
CPPTEST_PRINT(cpptest_define, __UINT8_T_MAX__)
#endif
#ifdef __UINT8_T_TYPE__
CPPTEST_PRINT(cpptest_define, __UINT8_T_TYPE__)
#endif
#ifdef __UINTMAX_C_SUFFIX__
CPPTEST_PRINT(cpptest_define, __UINTMAX_C_SUFFIX__)
#endif
#ifdef __UINTMAX_T_MAX__
CPPTEST_PRINT(cpptest_define, __UINTMAX_T_MAX__)
#endif
#ifdef __UINTMAX_T_TYPE__
CPPTEST_PRINT(cpptest_define, __UINTMAX_T_TYPE__)
#endif
#ifdef __UINTPTR_T_MAX__
CPPTEST_PRINT(cpptest_define, __UINTPTR_T_MAX__)
#endif
#ifdef __UINTPTR_T_TYPE__
CPPTEST_PRINT(cpptest_define, __UINTPTR_T_TYPE__)
#endif
#ifdef __UNSIGNED_CHAR_MAX__
CPPTEST_PRINT(cpptest_define, __UNSIGNED_CHAR_MAX__)
#endif
#ifdef __UNSIGNED_INT_MAX__
CPPTEST_PRINT(cpptest_define, __UNSIGNED_INT_MAX__)
#endif
#ifdef __UNSIGNED_LONG_LONG_MAX__
CPPTEST_PRINT(cpptest_define, __UNSIGNED_LONG_LONG_MAX__)
#endif
#ifdef __UNSIGNED_LONG_MAX__
CPPTEST_PRINT(cpptest_define, __UNSIGNED_LONG_MAX__)
#endif
#ifdef __UNSIGNED_SHORT_MAX__
CPPTEST_PRINT(cpptest_define, __UNSIGNED_SHORT_MAX__)
#endif
#ifdef __VA_STACK_ALIGN__
CPPTEST_PRINT(cpptest_define, __VA_STACK_ALIGN__)
#endif
#ifdef __VA_STACK_ALIGN_EXTRA_BEFORE__
CPPTEST_PRINT(cpptest_define, __VA_STACK_ALIGN_EXTRA_BEFORE__)
#endif
#ifdef __VA_STACK_DECREASING__
CPPTEST_PRINT(cpptest_define, __VA_STACK_DECREASING__)
#endif
#ifdef __WCHAR_T
CPPTEST_PRINT(cpptest_define, __WCHAR_T)
#endif
#ifdef __WCHAR_T_MAX__
CPPTEST_PRINT(cpptest_define, __WCHAR_T_MAX__)
#endif
#ifdef __WCHAR_T_SIZE__
CPPTEST_PRINT(cpptest_define, __WCHAR_T_SIZE__)
#endif
#ifdef __WCHAR_T_TYPE__
CPPTEST_PRINT(cpptest_define, __WCHAR_T_TYPE__)
#endif
#ifdef _RTSL_COMPARE_T
CPPTEST_PRINT(cpptest_define, _RTSL_COMPARE_T)
#endif
#ifdef __TARGET__
CPPTEST_PRINT(cpptest_define, __TARGET__)
#endif
#ifdef __CPU_NAME__
CPPTEST_PRINT(cpptest_define, __CPU_NAME__)
#endif
#ifdef __OS_DIR__
CPPTEST_PRINT(cpptest_define, __OS_DIR__)
#endif
#ifdef __OS_DIR
CPPTEST_PRINT(cpptest_define, __OS_DIR)
#endif
#ifdef __BSP_DIR_FULL__
CPPTEST_PRINT(cpptest_define, __BSP_DIR_FULL__)
#endif
#ifdef __FULL_DIR__
CPPTEST_PRINT(cpptest_define, __FULL_DIR__)
#endif
#ifdef __FULL_FILE__
CPPTEST_PRINT(cpptest_define, __FULL_FILE__)
#endif
#ifdef __LANGUAGE_ASM__
CPPTEST_PRINT(cpptest_define, __LANGUAGE_ASM__)
#endif
#ifdef __LANGUAGE_C__
CPPTEST_PRINT(cpptest_define, __LANGUAGE_C__)
#endif
#ifdef __LANGUAGE_CXX__
CPPTEST_PRINT(cpptest_define, __LANGUAGE_CXX__)
#endif
#ifdef __Japanese_Automotive_C__
CPPTEST_PRINT(cpptest_define, __Japanese_Automotive_C__)
#endif
#ifdef __PROTOTYPES__
CPPTEST_PRINT(cpptest_define, __PROTOTYPES__)
#endif
#ifdef __c_plusplus
CPPTEST_PRINT(cpptest_define, __c_plusplus)
#endif
#ifdef __EMBEDDED_CXX
CPPTEST_PRINT(cpptest_define, __EMBEDDED_CXX)
#endif
#ifdef __EXTENDED_EMBEDDED_CXX
CPPTEST_PRINT(cpptest_define, __EXTENDED_EMBEDDED_CXX)
#endif
#ifdef __EXTENDED_EMBEDDED_CXX_HEADERS
CPPTEST_PRINT(cpptest_define, __EXTENDED_EMBEDDED_CXX_HEADERS)
#endif
#ifdef __STANDARD_CXX
CPPTEST_PRINT(cpptest_define, __STANDARD_CXX)
#endif
#ifdef __STANDARD_CXX_HEADERS
CPPTEST_PRINT(cpptest_define, __STANDARD_CXX_HEADERS)
#endif
#ifdef __ghs__
CPPTEST_PRINT(cpptest_define, __ghs__)
#endif
#ifdef __ghs
CPPTEST_PRINT(cpptest_define, __ghs)
#endif
#ifdef __ghs_asm
CPPTEST_PRINT(cpptest_define, __ghs_asm)
#endif
#ifdef __GHS_REVISION_DATE
CPPTEST_PRINT(cpptest_define, __GHS_REVISION_DATE)
#endif
#ifdef __GHS_REVISION_VALUE
CPPTEST_PRINT(cpptest_define, __GHS_REVISION_VALUE)
#endif
#ifdef __GHS_VERSION_NUMBER
CPPTEST_PRINT(cpptest_define, __GHS_VERSION_NUMBER)
#endif
#ifdef __gnu_asm
CPPTEST_PRINT(cpptest_define, __gnu_asm)
#endif
#ifdef __unix_asm
CPPTEST_PRINT(cpptest_define, __unix_asm)
#endif
#ifdef __CHAR_BIT
CPPTEST_PRINT(cpptest_define, __CHAR_BIT)
#endif
#ifdef __FUNCPTR_BIT
CPPTEST_PRINT(cpptest_define, __FUNCPTR_BIT)
#endif
#ifdef __INT_BIT
CPPTEST_PRINT(cpptest_define, __INT_BIT)
#endif
#ifdef __LONG_BIT
CPPTEST_PRINT(cpptest_define, __LONG_BIT)
#endif
#ifdef __LLONG_BIT
CPPTEST_PRINT(cpptest_define, __LLONG_BIT)
#endif
#ifdef __PTR_BIT
CPPTEST_PRINT(cpptest_define, __PTR_BIT)
#endif
#ifdef __REG_BIT
CPPTEST_PRINT(cpptest_define, __REG_BIT)
#endif
#ifdef __SHRT_BIT
CPPTEST_PRINT(cpptest_define, __SHRT_BIT)
#endif
#ifdef __WCHAR_BIT
CPPTEST_PRINT(cpptest_define, __WCHAR_BIT)
#endif
#ifdef __Enum_Field_Is_Signed__
CPPTEST_PRINT(cpptest_define, __Enum_Field_Is_Signed__)
#endif
#ifdef __Enum_Field_Is_Unsigned__
CPPTEST_PRINT(cpptest_define, __Enum_Field_Is_Unsigned__)
#endif
#ifdef __Field_Is_Signed__
CPPTEST_PRINT(cpptest_define, __Field_Is_Signed__)
#endif
#ifdef __Field_Is_Unsigned__
CPPTEST_PRINT(cpptest_define, __Field_Is_Unsigned__)
#endif
#ifdef __Ptr_Is_Signed__
CPPTEST_PRINT(cpptest_define, __Ptr_Is_Signed__)
#endif
#ifdef __Ptr_Is_Unsigned__
CPPTEST_PRINT(cpptest_define, __Ptr_Is_Unsigned__)
#endif
#ifdef __Char_Is_Signed__
CPPTEST_PRINT(cpptest_define, __Char_Is_Signed__)
#endif
#ifdef __Char_Is_Unsigned__
CPPTEST_PRINT(cpptest_define, __Char_Is_Unsigned__)
#endif
#ifdef __WChar_Is_Signed__
CPPTEST_PRINT(cpptest_define, __WChar_Is_Signed__)
#endif
#ifdef __WChar_Is_Unsigned__
CPPTEST_PRINT(cpptest_define, __WChar_Is_Unsigned__)
#endif
#ifdef __DOUBLE_HL__
CPPTEST_PRINT(cpptest_define, __DOUBLE_HL__)
#endif
#ifdef __IeeeFloat__
CPPTEST_PRINT(cpptest_define, __IeeeFloat__)
#endif
#ifdef __NoFloat__
CPPTEST_PRINT(cpptest_define, __NoFloat__)
#endif
#ifdef __SoftwareDouble__
CPPTEST_PRINT(cpptest_define, __SoftwareDouble__)
#endif
#ifdef __SoftwareFloat__
CPPTEST_PRINT(cpptest_define, __SoftwareFloat__)
#endif
#ifdef __MISRA_i
CPPTEST_PRINT(cpptest_define, __MISRA_i)
#endif
#ifdef __ONLY_STANDARD_KEYWORDS_IN_C
CPPTEST_PRINT(cpptest_define, __ONLY_STANDARD_KEYWORDS_IN_C)
#endif
#ifdef __ghs_pic
CPPTEST_PRINT(cpptest_define, __ghs_pic)
#endif
#ifdef __ghs_pid
CPPTEST_PRINT(cpptest_define, __ghs_pid)
#endif
#ifdef __ghs_sda
CPPTEST_PRINT(cpptest_define, __ghs_sda)
#endif
#ifdef __ghs_sda_threshold
CPPTEST_PRINT(cpptest_define, __ghs_sda_threshold)
#endif
#ifdef __ghs_tda
CPPTEST_PRINT(cpptest_define, __ghs_tda)
#endif
#ifdef __ghs_zda
CPPTEST_PRINT(cpptest_define, __ghs_zda)
#endif
#ifdef __ghs_zda_threshold
CPPTEST_PRINT(cpptest_define, __ghs_zda_threshold)
#endif
#ifdef __GlobalRegisters
CPPTEST_PRINT(cpptest_define, __GlobalRegisters)
#endif
#ifdef __GHS_NOCOMMONS__
CPPTEST_PRINT(cpptest_define, __GHS_NOCOMMONS__)
#endif
#ifdef __ghs_alignment
CPPTEST_PRINT(cpptest_define, __ghs_alignment)
#endif
#ifdef __ghs_max_pack_value
CPPTEST_PRINT(cpptest_define, __ghs_max_pack_value)
#endif
#ifdef __ghs_packing
CPPTEST_PRINT(cpptest_define, __ghs_packing)
#endif
#ifdef __BASE__
CPPTEST_PRINT(cpptest_define, __BASE__)
#endif
#ifdef __BSD__
CPPTEST_PRINT(cpptest_define, __BSD__)
#endif
#ifdef __COFF__
CPPTEST_PRINT(cpptest_define, __COFF__)
#endif
#ifdef __GHS_Inline_Memory_Functions
CPPTEST_PRINT(cpptest_define, __GHS_Inline_Memory_Functions)
#endif
#ifdef __GHS_Inline_String_Functions
CPPTEST_PRINT(cpptest_define, __GHS_Inline_String_Functions)
#endif
#ifdef __GHS_Optimize_Inline
CPPTEST_PRINT(cpptest_define, __GHS_Optimize_Inline)
#endif
#ifdef __EDG_RUNTIME_USES_NAMESPACES
CPPTEST_PRINT(cpptest_define, __EDG_RUNTIME_USES_NAMESPACES)
#endif
#ifdef __EXCEPTION_HANDLING
CPPTEST_PRINT(cpptest_define, __EXCEPTION_HANDLING)
#endif
#ifdef __NAMESPACES
CPPTEST_PRINT(cpptest_define, __NAMESPACES)
#endif
#ifdef __THREADX
CPPTEST_PRINT(cpptest_define, __THREADX)
#endif
#ifdef TX_ENABLE_EVENT_LOGGING
CPPTEST_PRINT(cpptest_define, TX_ENABLE_EVENT_LOGGING)
#endif
#ifdef __Char_Is_Unsigned
CPPTEST_PRINT(cpptest_define, __Char_Is_Unsigned)
#endif
#ifdef __Int_Is_32
CPPTEST_PRINT(cpptest_define, __Int_Is_32)
#endif
#ifdef __Int_Is_64
CPPTEST_PRINT(cpptest_define, __Int_Is_64)
#endif
#ifdef __msw
CPPTEST_PRINT(cpptest_define, __msw)
#endif
#ifdef __LL_BIT
CPPTEST_PRINT(cpptest_define, __LL_BIT)
#endif
#ifdef __LL_Is_64
CPPTEST_PRINT(cpptest_define, __LL_Is_64)
#endif
#ifdef __Long_Is_32
CPPTEST_PRINT(cpptest_define, __Long_Is_32)
#endif
#ifdef __Long_Is_64
CPPTEST_PRINT(cpptest_define, __Long_Is_64)
#endif
#ifdef __Ptr_Is_32
CPPTEST_PRINT(cpptest_define, __Ptr_Is_32)
#endif
#ifdef __Ptr_Is_64
CPPTEST_PRINT(cpptest_define, __Ptr_Is_64)
#endif
#ifdef __Reg_Is_32
CPPTEST_PRINT(cpptest_define, __Reg_Is_32)
#endif
#ifdef __Reg_Is_64
CPPTEST_PRINT(cpptest_define, __Reg_Is_64)
#endif
#ifdef __WChar_Is_Int__
CPPTEST_PRINT(cpptest_define, __WChar_Is_Int__)
#endif
#ifdef __WChar_Is_Long__
CPPTEST_PRINT(cpptest_define, __WChar_Is_Long__)
#endif
#ifdef __WChar_Is_Short__
CPPTEST_PRINT(cpptest_define, __WChar_Is_Short__)
#endif
#ifdef __EFP_APU__
CPPTEST_PRINT(cpptest_define, __EFP_APU__)
#endif
#ifdef __MAC__
CPPTEST_PRINT(cpptest_define, __MAC__)
#endif
#ifdef __PowerPC__
CPPTEST_PRINT(cpptest_define, __PowerPC__)
#endif
#ifdef __SPE__
CPPTEST_PRINT(cpptest_define, __SPE__)
#endif
#ifdef __vle__
CPPTEST_PRINT(cpptest_define, __vle__)
#endif
#ifdef _NO_LONGLONG
CPPTEST_PRINT(cpptest_define, _NO_LONGLONG)
#endif
#ifdef _PTHREADS
CPPTEST_PRINT(cpptest_define, _PTHREADS)
#endif
#ifdef _REENTRANT
CPPTEST_PRINT(cpptest_define, _REENTRANT)
#endif
#ifdef __BSD
CPPTEST_PRINT(cpptest_define, __BSD)
#endif
#ifdef __CCOM__
CPPTEST_PRINT(cpptest_define, __CCOM__)
#endif
#ifdef __COFF
CPPTEST_PRINT(cpptest_define, __COFF)
#endif
#ifdef __Char_Is_Signed
CPPTEST_PRINT(cpptest_define, __Char_Is_Signed)
#endif
#ifdef __DOUBLE_HL
CPPTEST_PRINT(cpptest_define, __DOUBLE_HL)
#endif
#ifdef __ELF
CPPTEST_PRINT(cpptest_define, __ELF)
#endif
#ifdef __EMBEDDED_CXX_HEADERS
CPPTEST_PRINT(cpptest_define, __EMBEDDED_CXX_HEADERS)
#endif
#ifdef __GHS_NOCOMMONS
CPPTEST_PRINT(cpptest_define, __GHS_NOCOMMONS)
#endif
#ifdef __INTEGRITY
CPPTEST_PRINT(cpptest_define, __INTEGRITY)
#endif
#ifdef __IeeeFloat
CPPTEST_PRINT(cpptest_define, __IeeeFloat)
#endif
#ifdef __Japanese_Automotive_C
CPPTEST_PRINT(cpptest_define, __Japanese_Automotive_C)
#endif
#ifdef __LINUX
CPPTEST_PRINT(cpptest_define, __LINUX)
#endif
#ifdef __MAC
CPPTEST_PRINT(cpptest_define, __MAC)
#endif
#ifdef __NoFloat
CPPTEST_PRINT(cpptest_define, __NoFloat)
#endif
#ifdef __PowerPC
CPPTEST_PRINT(cpptest_define, __PowerPC)
#endif
#ifdef __Ptr_Is_Signed
CPPTEST_PRINT(cpptest_define, __Ptr_Is_Signed)
#endif
#ifdef __Ptr_Is_Unsigned
CPPTEST_PRINT(cpptest_define, __Ptr_Is_Unsigned)
#endif
#ifdef __SoftwareDouble
CPPTEST_PRINT(cpptest_define, __SoftwareDouble)
#endif
#ifdef __SoftwareFloat
CPPTEST_PRINT(cpptest_define, __SoftwareFloat)
#endif
#ifdef __USER_LABEL_PREFIX
CPPTEST_PRINT(cpptest_define, __USER_LABEL_PREFIX)
#endif
#ifdef __ghs_fprecise
CPPTEST_PRINT(cpptest_define, __ghs_fprecise)
#endif
#ifdef __ghs_psinfo
CPPTEST_PRINT(cpptest_define, __ghs_psinfo)
#endif
#ifdef __ghs_stdcall
CPPTEST_PRINT(cpptest_define, __ghs_stdcall)
#endif
#ifdef __ghs_struct_min_alignment
CPPTEST_PRINT(cpptest_define, __ghs_struct_min_alignment)
#endif
#ifdef __linux
CPPTEST_PRINT(cpptest_define, __linux)
#endif
#ifdef pixel
CPPTEST_PRINT(cpptest_define, pixel)
#endif
#ifdef vector
CPPTEST_PRINT(cpptest_define, vector)
#endif
#ifdef __NO_LONGLONG
CPPTEST_PRINT(cpptest_define, __NO_LONGLONG)
#endif
#ifdef __ghs_c_int__
CPPTEST_PRINT(cpptest_define, __ghs_c_int__)
#endif
#ifdef __PPC64__
CPPTEST_PRINT(cpptest_define, __PPC64__)
#endif
#ifdef __PPC64_ABI__
CPPTEST_PRINT(cpptest_define, __PPC64_ABI__)
#endif
#ifdef __ghs_fprecise__
CPPTEST_PRINT(cpptest_define, __ghs_fprecise__)
#endif
#ifdef __GHS_NO_ZERO_COMMONS__
CPPTEST_PRINT(cpptest_define, __GHS_NO_ZERO_COMMONS__)
#endif
#ifdef __AUTO_TYPE
CPPTEST_PRINT(cpptest_define, __AUTO_TYPE)
#endif
#ifdef __RANGE_BASED_FOR
CPPTEST_PRINT(cpptest_define, __RANGE_BASED_FOR)
#endif
#ifdef __LLP64__
CPPTEST_PRINT(cpptest_define, __LLP64__)
#endif
#ifdef __EDG_ELEM_COUNT_PARAM_TYPE
CPPTEST_PRINT(cpptest_define, __EDG_ELEM_COUNT_PARAM_TYPE)
#endif
#ifdef __EDG_NULL_EH_REGION_NUMBER
CPPTEST_PRINT(cpptest_define, __EDG_NULL_EH_REGION_NUMBER)
#endif
#ifdef __EDG_REGION_NUMBER_TYPE
CPPTEST_PRINT(cpptest_define, __EDG_REGION_NUMBER_TYPE)
#endif
#ifdef __EDG_VAR_HANDLE_TYPE
CPPTEST_PRINT(cpptest_define, __EDG_VAR_HANDLE_TYPE)
#endif
#ifdef __EDG_JMP_BUF_NUM_ELEMENTS
CPPTEST_PRINT(cpptest_define, __EDG_JMP_BUF_NUM_ELEMENTS)
#endif
#ifdef __EDG_JMP_BUF_ELEMENT_TYPE
CPPTEST_PRINT(cpptest_define, __EDG_JMP_BUF_ELEMENT_TYPE)
#endif
#ifdef __REGISTER_MODEL__
CPPTEST_PRINT(cpptest_define, __REGISTER_MODEL__)
#endif
#ifdef __REGISTER_MODEL_REG20__
CPPTEST_PRINT(cpptest_define, __REGISTER_MODEL_REG20__)
#endif
#ifdef __REGISTER_MODEL_REG16__
CPPTEST_PRINT(cpptest_define, __REGISTER_MODEL_REG16__)
#endif
#ifdef __ICC430__
CPPTEST_PRINT(cpptest_define, __ICC430__)
#endif
#ifdef __IAR_SYSTEMS_ICC
CPPTEST_PRINT(cpptest_define, __IAR_SYSTEMS_ICC)
#endif
#ifdef __DATA_MODEL_SMALL__
CPPTEST_PRINT(cpptest_define, __DATA_MODEL_SMALL__)
#endif
#ifdef __DATA_MODEL_MEDIUM__
CPPTEST_PRINT(cpptest_define, __DATA_MODEL_MEDIUM__)
#endif
#ifdef __DATA_MODEL_LARGE__
CPPTEST_PRINT(cpptest_define, __DATA_MODEL_LARGE__)
#endif
#ifdef __430__
CPPTEST_PRINT(cpptest_define, __430__)
#endif
#ifdef __430X__
CPPTEST_PRINT(cpptest_define, __430X__)
#endif
#ifdef __PRAGMA_PACK_ON__
CPPTEST_PRINT(cpptest_define, __PRAGMA_PACK_ON__)
#endif
#ifdef __INT_FAST64_SIZE_PREFIX__
CPPTEST_PRINT(cpptest_define, __INT_FAST64_SIZE_PREFIX__)
#endif
#ifdef __UINT_FAST64_T_MAX__
CPPTEST_PRINT(cpptest_define, __UINT_FAST64_T_MAX__)
#endif
#ifdef __UINT_FAST64_T_TYPE__
CPPTEST_PRINT(cpptest_define, __UINT_FAST64_T_TYPE__)
#endif
#ifdef __INT_FAST64_T_MIN__
CPPTEST_PRINT(cpptest_define, __INT_FAST64_T_MIN__)
#endif
#ifdef __INT_FAST64_T_MAX__
CPPTEST_PRINT(cpptest_define, __INT_FAST64_T_MAX__)
#endif
#ifdef __INT_FAST64_T_TYPE__
CPPTEST_PRINT(cpptest_define, __INT_FAST64_T_TYPE__)
#endif
#ifdef __INT_LEAST64_SIZE_PREFIX__
CPPTEST_PRINT(cpptest_define, __INT_LEAST64_SIZE_PREFIX__)
#endif
#ifdef __UINT64_C_SUFFIX__
CPPTEST_PRINT(cpptest_define, __UINT64_C_SUFFIX__)
#endif
#ifdef __INT64_C_SUFFIX__
CPPTEST_PRINT(cpptest_define, __INT64_C_SUFFIX__)
#endif
#ifdef __UINT_LEAST64_T_MAX__
CPPTEST_PRINT(cpptest_define, __UINT_LEAST64_T_MAX__)
#endif
#ifdef __UINT_LEAST64_T_TYPE__
CPPTEST_PRINT(cpptest_define, __UINT_LEAST64_T_TYPE__)
#endif
#ifdef __INT_LEAST64_T_MIN__
CPPTEST_PRINT(cpptest_define, __INT_LEAST64_T_MIN__)
#endif
#ifdef __INT_LEAST64_T_MAX__
CPPTEST_PRINT(cpptest_define, __INT_LEAST64_T_MAX__)
#endif
#ifdef __INT_LEAST64_T_TYPE__
CPPTEST_PRINT(cpptest_define, __INT_LEAST64_T_TYPE__)
#endif
#ifdef __INT64_SIZE_PREFIX__
CPPTEST_PRINT(cpptest_define, __INT64_SIZE_PREFIX__)
#endif
#ifdef __UINT64_T_MAX__
CPPTEST_PRINT(cpptest_define, __UINT64_T_MAX__)
#endif
#ifdef __UINT64_T_TYPE__
CPPTEST_PRINT(cpptest_define, __UINT64_T_TYPE__)
#endif
#ifdef __INT64_T_MIN__
CPPTEST_PRINT(cpptest_define, __INT64_T_MIN__)
#endif
#ifdef __INT64_T_MAX__
CPPTEST_PRINT(cpptest_define, __INT64_T_MAX__)
#endif
#ifdef __INT64_T_TYPE__
CPPTEST_PRINT(cpptest_define, __INT64_T_TYPE__)
#endif
#ifdef __POSITION_INDEPENDENT_CODE__
CPPTEST_PRINT(cpptest_define, __POSITION_INDEPENDENT_CODE__)
#endif
#ifdef M16C
CPPTEST_PRINT(cpptest_define, M16C)
#endif
#ifdef NC30
CPPTEST_PRINT(cpptest_define, NC30)
#endif
#ifdef __R8C__
CPPTEST_PRINT(cpptest_define, __R8C__)
#endif
#ifdef __NEAR__
CPPTEST_PRINT(cpptest_define, __NEAR__)
#endif
#ifdef __SIZET_16__
CPPTEST_PRINT(cpptest_define, __SIZET_16__)
#endif
#ifdef __PTRDIFFT_16__
CPPTEST_PRINT(cpptest_define, __PTRDIFFT_16__)
#endif
#ifdef __DOUBLE_32__
CPPTEST_PRINT(cpptest_define, __DOUBLE_32__)
#endif
#ifdef __DEF_HEAP_MEM__
CPPTEST_PRINT(cpptest_define, __DEF_HEAP_MEM__)
#endif
#ifdef __DEF_PTR_MEM__
CPPTEST_PRINT(cpptest_define, __DEF_PTR_MEM__)
#endif
#ifdef __AAPCS__
CPPTEST_PRINT(cpptest_define, __AAPCS__)
#endif
#ifdef __ARM4TM__
CPPTEST_PRINT(cpptest_define, __ARM4TM__)
#endif
#ifdef __CPU_MODE__
CPPTEST_PRINT(cpptest_define, __CPU_MODE__)
#endif
#ifdef __ICCARM__
CPPTEST_PRINT(cpptest_define, __ICCARM__)
#endif
#ifdef __HAS_PACKED__
CPPTEST_PRINT(cpptest_define, __HAS_PACKED__)
#endif
#ifdef __HAS_JOINED_TYPES__
CPPTEST_PRINT(cpptest_define, __HAS_JOINED_TYPES__)
#endif
#ifdef __BOOL_SIZE__
CPPTEST_PRINT(cpptest_define, __BOOL_SIZE__)
#endif
#ifdef __DEF_PTR_SIZE__
CPPTEST_PRINT(cpptest_define, __DEF_PTR_SIZE__)
#endif
#ifdef __STDC_NO_VLA__
CPPTEST_PRINT(cpptest_define, __STDC_NO_VLA__)
#endif
#ifdef __STDC_NO_ATOMICS__
CPPTEST_PRINT(cpptest_define, __STDC_NO_ATOMICS__)
#endif
#ifdef __AAPCS_VFP__
CPPTEST_PRINT(cpptest_define, __AAPCS_VFP__)
#endif
#ifdef __ARM_ADVANCED_SIMD__
CPPTEST_PRINT(cpptest_define, __ARM_ADVANCED_SIMD__)
#endif
#ifdef __ARM_MEDIA__
CPPTEST_PRINT(cpptest_define, __ARM_MEDIA__)
#endif
#ifdef __ARM_MPCORE__
CPPTEST_PRINT(cpptest_define, __ARM_MPCORE__)
#endif
#ifdef __ARM_PROFILE_M__
CPPTEST_PRINT(cpptest_define, __ARM_PROFILE_M__)
#endif
#ifdef __ARM5__
CPPTEST_PRINT(cpptest_define, __ARM5__)
#endif
#ifdef __ARM5E__
CPPTEST_PRINT(cpptest_define, __ARM5E__)
#endif
#ifdef __ARM5T__
CPPTEST_PRINT(cpptest_define, __ARM5T__)
#endif
#ifdef __ARM5TM__
CPPTEST_PRINT(cpptest_define, __ARM5TM__)
#endif
#ifdef __ARM6__
CPPTEST_PRINT(cpptest_define, __ARM6__)
#endif
#ifdef __ARM6M__
CPPTEST_PRINT(cpptest_define, __ARM6M__)
#endif
#ifdef __ARM6MEDIA__
CPPTEST_PRINT(cpptest_define, __ARM6MEDIA__)
#endif
#ifdef __ARM6SM__
CPPTEST_PRINT(cpptest_define, __ARM6SM__)
#endif
#ifdef __ARM6T2__
CPPTEST_PRINT(cpptest_define, __ARM6T2__)
#endif
#ifdef __ARM7__
CPPTEST_PRINT(cpptest_define, __ARM7__)
#endif
#ifdef __ARM7A__
CPPTEST_PRINT(cpptest_define, __ARM7A__)
#endif
#ifdef __ARM7EM__
CPPTEST_PRINT(cpptest_define, __ARM7EM__)
#endif
#ifdef __ARM7M__
CPPTEST_PRINT(cpptest_define, __ARM7M__)
#endif
#ifdef __ARM7R__
CPPTEST_PRINT(cpptest_define, __ARM7R__)
#endif
#ifdef __ARM7S__
CPPTEST_PRINT(cpptest_define, __ARM7S__)
#endif
#ifdef __ARMFPV5__
CPPTEST_PRINT(cpptest_define, __ARMFPV5__)
#endif
#ifdef __ARMVFP__
CPPTEST_PRINT(cpptest_define, __ARMVFP__)
#endif
#ifdef __ARMVFP_D16__
CPPTEST_PRINT(cpptest_define, __ARMVFP_D16__)
#endif
#ifdef __ARMVFP_FP16__
CPPTEST_PRINT(cpptest_define, __ARMVFP_FP16__)
#endif
#ifdef __ARMVFP_SP__
CPPTEST_PRINT(cpptest_define, __ARMVFP_SP__)
#endif
#ifdef __ARMVFPV1__
CPPTEST_PRINT(cpptest_define, __ARMVFPV1__)
#endif
#ifdef __ARMVFPV2__
CPPTEST_PRINT(cpptest_define, __ARMVFPV2__)
#endif
#ifdef __ARMVFPV3__
CPPTEST_PRINT(cpptest_define, __ARMVFPV3__)
#endif
#ifdef __ARMVFPV3_D16__
CPPTEST_PRINT(cpptest_define, __ARMVFPV3_D16__)
#endif
#ifdef __ARMVFPV3_FP16__
CPPTEST_PRINT(cpptest_define, __ARMVFPV3_FP16__)
#endif
#ifdef __ARMVFPV4__
CPPTEST_PRINT(cpptest_define, __ARMVFPV4__)
#endif
#ifdef __INTERWORKING__
CPPTEST_PRINT(cpptest_define, __INTERWORKING__)
#endif
#ifdef __EDG_CPP11_IL_EXTENSIONS_SUPPORTED
CPPTEST_PRINT(cpptest_define, __EDG_CPP11_IL_EXTENSIONS_SUPPORTED)
#endif
#ifdef __CHAR16_T_AND_CHAR32_T
CPPTEST_PRINT(cpptest_define, __CHAR16_T_AND_CHAR32_T)
#endif
#ifdef __VARIADIC_TEMPLATES
CPPTEST_PRINT(cpptest_define, __VARIADIC_TEMPLATES)
#endif
#ifdef __STDCPP_THREADS__
CPPTEST_PRINT(cpptest_define, __STDCPP_THREADS__)
#endif
#ifdef __EDG_CONSTEXPR_ENABLED__
CPPTEST_PRINT(cpptest_define, __EDG_CONSTEXPR_ENABLED__)
#endif
#ifdef __cpp_unicode_characters
CPPTEST_PRINT(cpptest_define, __cpp_unicode_characters)
#endif
#ifdef __cpp_attributes
CPPTEST_PRINT(cpptest_define, __cpp_attributes)
#endif
#ifdef __cpp_binary_literals
CPPTEST_PRINT(cpptest_define, __cpp_binary_literals)
#endif
#ifdef __cpp_decltype
CPPTEST_PRINT(cpptest_define, __cpp_decltype)
#endif
#ifdef __cpp_decltype_auto
CPPTEST_PRINT(cpptest_define, __cpp_decltype_auto)
#endif
#ifdef __cpp_lambdas
CPPTEST_PRINT(cpptest_define, __cpp_lambdas)
#endif
#ifdef __cpp_raw_strings
CPPTEST_PRINT(cpptest_define, __cpp_raw_strings)
#endif
#ifdef __cpp_rvalue_references
CPPTEST_PRINT(cpptest_define, __cpp_rvalue_references)
#endif
#ifdef __cpp_static_assert
CPPTEST_PRINT(cpptest_define, __cpp_static_assert)
#endif
#ifdef __cpp_unicode_literals
CPPTEST_PRINT(cpptest_define, __cpp_unicode_literals)
#endif
#ifdef __cpp_user_defined_literals
CPPTEST_PRINT(cpptest_define, __cpp_user_defined_literals)
#endif
#ifdef __cpp_variadic_templates
CPPTEST_PRINT(cpptest_define, __cpp_variadic_templates)
#endif
#ifdef __cpp_constexpr
CPPTEST_PRINT(cpptest_define, __cpp_constexpr)
#endif
#ifdef __RWPI__
CPPTEST_PRINT(cpptest_define, __RWPI__)
#endif
#ifdef __RTTI__
CPPTEST_PRINT(cpptest_define, __RTTI__)
#endif
#ifdef __IASMARM__
CPPTEST_PRINT(cpptest_define, __IASMARM__)
#endif
#ifdef __ARM_ARCH
CPPTEST_PRINT(cpptest_define, __ARM_ARCH)
#endif
#ifdef __ARM_ARCH_ISA_ARM
CPPTEST_PRINT(cpptest_define, __ARM_ARCH_ISA_ARM)
#endif
#ifdef __ARM_ARCH_ISA_THUMB
CPPTEST_PRINT(cpptest_define, __ARM_ARCH_ISA_THUMB)
#endif
#ifdef __ARM_ARCH_PROFILE
CPPTEST_PRINT(cpptest_define, __ARM_ARCH_PROFILE)
#endif
#ifdef __ARM_BIG_ENDIAN
CPPTEST_PRINT(cpptest_define, __ARM_BIG_ENDIAN)
#endif
#ifdef __ARM_FEATURE_CMSE
CPPTEST_PRINT(cpptest_define, __ARM_FEATURE_CMSE)
#endif
#ifdef __ARM_FEATURE_DSP
CPPTEST_PRINT(cpptest_define, __ARM_FEATURE_DSP)
#endif
#ifdef __ARM_FEATURE_IDIV
CPPTEST_PRINT(cpptest_define, __ARM_FEATURE_IDIV)
#endif
#ifdef __EXCEPTIONS__
CPPTEST_PRINT(cpptest_define, __EXCEPTIONS__)
#endif
#ifdef __STDC_LIB_EXT1__
CPPTEST_PRINT(cpptest_define, __STDC_LIB_EXT1__)
#endif
#ifdef __STDC_NO_THREADS__
CPPTEST_PRINT(cpptest_define, __STDC_NO_THREADS__)
#endif
#ifdef __STDC_WANT_LIB_EXT1__
CPPTEST_PRINT(cpptest_define, __STDC_WANT_LIB_EXT1__)
#endif
#ifdef __STDC_UTF16__
CPPTEST_PRINT(cpptest_define, __STDC_UTF16__)
#endif
#ifdef __STDC_UTF32__
CPPTEST_PRINT(cpptest_define, __STDC_UTF32__)
#endif
#ifdef __aarch64__
CPPTEST_PRINT(cpptest_define, __aarch64__)
#endif
#ifdef __ARM_32BIT_STATE
CPPTEST_PRINT(cpptest_define, __ARM_32BIT_STATE)
#endif
#ifdef __ARM_64BIT_STATE
CPPTEST_PRINT(cpptest_define, __ARM_64BIT_STATE)
#endif
#ifdef __ARM_FEATURE_AES
CPPTEST_PRINT(cpptest_define, __ARM_FEATURE_AES)
#endif
#ifdef __ARM_FEATURE_FP16_FML
CPPTEST_PRINT(cpptest_define, __ARM_FEATURE_FP16_FML)
#endif
#ifdef __ARM_FEATURE_QRDMX
CPPTEST_PRINT(cpptest_define, __ARM_FEATURE_QRDMX)
#endif
#ifdef __ARM_FEATURE_SHA2
CPPTEST_PRINT(cpptest_define, __ARM_FEATURE_SHA2)
#endif
#ifdef __ARM_FEATURE_SHA3
CPPTEST_PRINT(cpptest_define, __ARM_FEATURE_SHA3)
#endif
#ifdef __ARM_FEATURE_SHA512
CPPTEST_PRINT(cpptest_define, __ARM_FEATURE_SHA512)
#endif
#ifdef __ARM_FEATURE_SM3
CPPTEST_PRINT(cpptest_define, __ARM_FEATURE_SM3)
#endif
#ifdef __ARM_FEATURE_SM4
CPPTEST_PRINT(cpptest_define, __ARM_FEATURE_SM4)
#endif
#ifdef __ilp32__
CPPTEST_PRINT(cpptest_define, __ilp32__)
#endif
#ifdef __lp64__
CPPTEST_PRINT(cpptest_define, __lp64__)
#endif
#ifdef __CORE_V1__
CPPTEST_PRINT(cpptest_define, __CORE_V1__)
#endif
#ifdef __CORE_V2__
CPPTEST_PRINT(cpptest_define, __CORE_V2__)
#endif
#ifdef __DOUBLE__
CPPTEST_PRINT(cpptest_define, __DOUBLE__)
#endif
#ifdef __FAR__
CPPTEST_PRINT(cpptest_define, __FAR__)
#endif
#ifdef __FPU__
CPPTEST_PRINT(cpptest_define, __FPU__)
#endif
#ifdef __HUGE__
CPPTEST_PRINT(cpptest_define, __HUGE__)
#endif
#ifdef __ICCRX__
CPPTEST_PRINT(cpptest_define, __ICCRX__)
#endif
#ifdef __INTSIZE__
CPPTEST_PRINT(cpptest_define, __INTSIZE__)
#endif
#ifdef __ROPI__
CPPTEST_PRINT(cpptest_define, __ROPI__)
#endif
#ifdef __ANDROID__
CPPTEST_PRINT(cpptest_define, __ANDROID__)
#endif
#ifdef __APPLE__
CPPTEST_PRINT(cpptest_define, __APPLE__)
#endif
#ifdef __BCOPT__
CPPTEST_PRINT(cpptest_define, __BCOPT__)
#endif
#ifdef __BCPLUSPLUS__
CPPTEST_PRINT(cpptest_define, __BCPLUSPLUS__)
#endif
#ifdef __BORLANDC__
CPPTEST_PRINT(cpptest_define, __BORLANDC__)
#endif
#ifdef __CDECL__
CPPTEST_PRINT(cpptest_define, __CDECL__)
#endif
#ifdef __CGVER__
CPPTEST_PRINT(cpptest_define, __CGVER__)
#endif
#ifdef __clang__
CPPTEST_PRINT(cpptest_define, __clang__)
#endif
#ifdef __CODEGEARC__
CPPTEST_PRINT(cpptest_define, __CODEGEARC__)
#endif
#ifdef __CODEGEARC_VERSION__
CPPTEST_PRINT(cpptest_define, __CODEGEARC_VERSION__)
#endif
#ifdef __CODEGUARD__
CPPTEST_PRINT(cpptest_define, __CODEGUARD__)
#endif
#ifdef __CONSOLE__
CPPTEST_PRINT(cpptest_define, __CONSOLE__)
#endif
#ifdef __DLL__
CPPTEST_PRINT(cpptest_define, __DLL__)
#endif
#ifdef __FASTCALL__
CPPTEST_PRINT(cpptest_define, __FASTCALL__)
#endif
#ifdef __FLAT__
CPPTEST_PRINT(cpptest_define, __FLAT__)
#endif
#ifdef __i386__
CPPTEST_PRINT(cpptest_define, __i386__)
#endif
#ifdef __KR__
CPPTEST_PRINT(cpptest_define, __KR__)
#endif
#ifdef __MACH__
CPPTEST_PRINT(cpptest_define, __MACH__)
#endif
#ifdef __MFC_COMPAT__
CPPTEST_PRINT(cpptest_define, __MFC_COMPAT__)
#endif
#ifdef __MSFASTCALL__
CPPTEST_PRINT(cpptest_define, __MSFASTCALL__)
#endif
#ifdef __MT__
CPPTEST_PRINT(cpptest_define, __MT__)
#endif
#ifdef __PASCAL__
CPPTEST_PRINT(cpptest_define, __PASCAL__)
#endif
#ifdef _PUSHPOP_SUPPORTED
CPPTEST_PRINT(cpptest_define, _PUSHPOP_SUPPORTED)
#endif
#ifdef __RTLDLL
CPPTEST_PRINT(cpptest_define, __RTLDLL)
#endif
#ifdef _STDCALL_SUPPORTED
CPPTEST_PRINT(cpptest_define, _STDCALL_SUPPORTED)
#endif
#ifdef __TCPLUSPLUS__
CPPTEST_PRINT(cpptest_define, __TCPLUSPLUS__)
#endif
#ifdef __TEMPLATES__
CPPTEST_PRINT(cpptest_define, __TEMPLATES__)
#endif
#ifdef __TLS__
CPPTEST_PRINT(cpptest_define, __TLS__)
#endif
#ifdef __TURBOC__
CPPTEST_PRINT(cpptest_define, __TURBOC__)
#endif
#ifdef _UNICODE
CPPTEST_PRINT(cpptest_define, _UNICODE)
#endif
#ifdef UNICODE
CPPTEST_PRINT(cpptest_define, UNICODE)
#endif
#ifdef __UNIX__
CPPTEST_PRINT(cpptest_define, __UNIX__)
#endif
#ifdef __UUID_SUPPORT__
CPPTEST_PRINT(cpptest_define, __UUID_SUPPORT__)
#endif
#ifdef _Windows
CPPTEST_PRINT(cpptest_define, _Windows)
#endif
#ifdef __WIN32__
CPPTEST_PRINT(cpptest_define, __WIN32__)
#endif
#ifdef __XDLLMT__
CPPTEST_PRINT(cpptest_define, __XDLLMT__)
#endif
#ifdef __linux__
CPPTEST_PRINT(cpptest_define, __linux__)
#endif
#ifdef __COUNTER__
CPPTEST_PRINT(cpptest_define, __COUNTER__)
#endif
#ifdef __CWCC__
CPPTEST_PRINT(cpptest_define, __CWCC__)
#endif
#ifdef __CWBE__
CPPTEST_PRINT(cpptest_define, __CWBE__)
#endif
#ifdef __CWBUILD__
CPPTEST_PRINT(cpptest_define, __CWBUILD__)
#endif
#ifdef __CASM__
CPPTEST_PRINT(cpptest_define, __CASM__)
#endif
#ifdef __MWERKS__
CPPTEST_PRINT(cpptest_define, __MWERKS__)
#endif
#ifdef __KINETIS__
CPPTEST_PRINT(cpptest_define, __KINETIS__)
#endif
#ifdef __optlevel0
CPPTEST_PRINT(cpptest_define, __optlevel0)
#endif
#ifdef __optlevel1
CPPTEST_PRINT(cpptest_define, __optlevel1)
#endif
#ifdef __optlevel2
CPPTEST_PRINT(cpptest_define, __optlevel2)
#endif
#ifdef __optlevel3
CPPTEST_PRINT(cpptest_define, __optlevel3)
#endif
#ifdef __optlevel4
CPPTEST_PRINT(cpptest_define, __optlevel4)
#endif
#ifdef __profile__
CPPTEST_PRINT(cpptest_define, __profile__)
#endif
#ifdef __IA64_CPP_ABI__
CPPTEST_PRINT(cpptest_define, __IA64_CPP_ABI__)
#endif
#ifdef __IA64_CPP_ABI_ARM__
CPPTEST_PRINT(cpptest_define, __IA64_CPP_ABI_ARM__)
#endif
#ifdef __thumb
CPPTEST_PRINT(cpptest_define, __thumb)
#endif
#ifdef __thumb2
CPPTEST_PRINT(cpptest_define, __thumb2)
#endif
#ifdef __thumb2__
CPPTEST_PRINT(cpptest_define, __thumb2__)
#endif
#ifdef __SEMIHOSTING
CPPTEST_PRINT(cpptest_define, __SEMIHOSTING)
#endif
#ifdef __APCS_INTERWORKING
CPPTEST_PRINT(cpptest_define, __APCS_INTERWORKING)
#endif
#ifdef __VFPV4__
CPPTEST_PRINT(cpptest_define, __VFPV4__)
#endif
#ifdef __TARGET_CPU_ARM1136JF_S
CPPTEST_PRINT(cpptest_define, __TARGET_CPU_ARM1136JF_S)
#endif
#ifdef __PALMOS_ARMLET__
CPPTEST_PRINT(cpptest_define, __PALMOS_ARMLET__)
#endif
#ifdef __PACE_NATIVE_OBJECT__
CPPTEST_PRINT(cpptest_define, __PACE_NATIVE_OBJECT__)
#endif
#ifdef __APCS_32__
CPPTEST_PRINT(cpptest_define, __APCS_32__)
#endif
#ifdef __ARM_ARCH_5T__
CPPTEST_PRINT(cpptest_define, __ARM_ARCH_5T__)
#endif
#ifdef __ARM_EABI__
CPPTEST_PRINT(cpptest_define, __ARM_EABI__)
#endif
#ifdef __ARMEL__
CPPTEST_PRINT(cpptest_define, __ARMEL__)
#endif
#ifdef __DBL_HAS_DENORM__
CPPTEST_PRINT(cpptest_define, __DBL_HAS_DENORM__)
#endif
#ifdef __DEC_EVAL_METHOD__
CPPTEST_PRINT(cpptest_define, __DEC_EVAL_METHOD__)
#endif
#ifdef __DEC128_DEN__
CPPTEST_PRINT(cpptest_define, __DEC128_DEN__)
#endif
#ifdef __DEC128_EPSILON__
CPPTEST_PRINT(cpptest_define, __DEC128_EPSILON__)
#endif
#ifdef __DEC128_MANT_DIG__
CPPTEST_PRINT(cpptest_define, __DEC128_MANT_DIG__)
#endif
#ifdef __DEC128_MAX__
CPPTEST_PRINT(cpptest_define, __DEC128_MAX__)
#endif
#ifdef __DEC128_MAX_EXP__
CPPTEST_PRINT(cpptest_define, __DEC128_MAX_EXP__)
#endif
#ifdef __DEC128_MIN__
CPPTEST_PRINT(cpptest_define, __DEC128_MIN__)
#endif
#ifdef __DEC128_MIN_EXP__
CPPTEST_PRINT(cpptest_define, __DEC128_MIN_EXP__)
#endif
#ifdef __DEC32_DEN__
CPPTEST_PRINT(cpptest_define, __DEC32_DEN__)
#endif
#ifdef __DEC32_EPSILON__
CPPTEST_PRINT(cpptest_define, __DEC32_EPSILON__)
#endif
#ifdef __DEC32_MANT_DIG__
CPPTEST_PRINT(cpptest_define, __DEC32_MANT_DIG__)
#endif
#ifdef __DEC32_MAX__
CPPTEST_PRINT(cpptest_define, __DEC32_MAX__)
#endif
#ifdef __DEC32_MAX_EXP__
CPPTEST_PRINT(cpptest_define, __DEC32_MAX_EXP__)
#endif
#ifdef __DEC32_MIN__
CPPTEST_PRINT(cpptest_define, __DEC32_MIN__)
#endif
#ifdef __DEC32_MIN_EXP__
CPPTEST_PRINT(cpptest_define, __DEC32_MIN_EXP__)
#endif
#ifdef __DEC64_DEN__
CPPTEST_PRINT(cpptest_define, __DEC64_DEN__)
#endif
#ifdef __DEC64_EPSILON__
CPPTEST_PRINT(cpptest_define, __DEC64_EPSILON__)
#endif
#ifdef __DEC64_MANT_DIG__
CPPTEST_PRINT(cpptest_define, __DEC64_MANT_DIG__)
#endif
#ifdef __DEC64_MAX__
CPPTEST_PRINT(cpptest_define, __DEC64_MAX__)
#endif
#ifdef __DEC64_MAX_EXP__
CPPTEST_PRINT(cpptest_define, __DEC64_MAX_EXP__)
#endif
#ifdef __DEC64_MIN__
CPPTEST_PRINT(cpptest_define, __DEC64_MIN__)
#endif
#ifdef __DEC64_MIN_EXP__
CPPTEST_PRINT(cpptest_define, __DEC64_MIN_EXP__)
#endif
#ifdef __FLT_HAS_DENORM__
CPPTEST_PRINT(cpptest_define, __FLT_HAS_DENORM__)
#endif
#ifdef __gnu_linux__
CPPTEST_PRINT(cpptest_define, __gnu_linux__)
#endif
#ifdef __GNUC_GNU_INLINE__
CPPTEST_PRINT(cpptest_define, __GNUC_GNU_INLINE__)
#endif
#ifdef __GXX_TYPEINFO_EQUALITY_INLINE
CPPTEST_PRINT(cpptest_define, __GXX_TYPEINFO_EQUALITY_INLINE)
#endif
#ifdef __LDBL_HAS_DENORM__
CPPTEST_PRINT(cpptest_define, __LDBL_HAS_DENORM__)
#endif
#ifdef __linux
CPPTEST_PRINT(cpptest_define, __linux)
#endif
#ifdef __SIZEOF_DOUBLE__
CPPTEST_PRINT(cpptest_define, __SIZEOF_DOUBLE__)
#endif
#ifdef __SIZEOF_FLOAT__
CPPTEST_PRINT(cpptest_define, __SIZEOF_FLOAT__)
#endif
#ifdef __SIZEOF_INT__
CPPTEST_PRINT(cpptest_define, __SIZEOF_INT__)
#endif
#ifdef __SIZEOF_LONG__
CPPTEST_PRINT(cpptest_define, __SIZEOF_LONG__)
#endif
#ifdef __SIZEOF_LONG_DOUBLE__
CPPTEST_PRINT(cpptest_define, __SIZEOF_LONG_DOUBLE__)
#endif
#ifdef __SIZEOF_LONG_LONG__
CPPTEST_PRINT(cpptest_define, __SIZEOF_LONG_LONG__)
#endif
#ifdef __SIZEOF_POINTER__
CPPTEST_PRINT(cpptest_define, __SIZEOF_POINTER__)
#endif
#ifdef __SIZEOF_PTRDIFF_T__
CPPTEST_PRINT(cpptest_define, __SIZEOF_PTRDIFF_T__)
#endif
#ifdef __SIZEOF_SHORT__
CPPTEST_PRINT(cpptest_define, __SIZEOF_SHORT__)
#endif
#ifdef __SIZEOF_SIZE_T__
CPPTEST_PRINT(cpptest_define, __SIZEOF_SIZE_T__)
#endif
#ifdef __SIZEOF_WCHAR_T__
CPPTEST_PRINT(cpptest_define, __SIZEOF_WCHAR_T__)
#endif
#ifdef __SIZEOF_WINT_T__
CPPTEST_PRINT(cpptest_define, __SIZEOF_WINT_T__)
#endif
#ifdef __THUMB_INTERWORK__
CPPTEST_PRINT(cpptest_define, __THUMB_INTERWORK__)
#endif
#ifdef __VFP_FP__
CPPTEST_PRINT(cpptest_define, __VFP_FP__)
#endif
#ifdef linux
CPPTEST_PRINT(cpptest_define, linux)
#endif
#ifdef __GXX_WEAK__
CPPTEST_PRINT(cpptest_define, __GXX_WEAK__)
#endif
#ifdef __GXX_RTTI
CPPTEST_PRINT(cpptest_define, __GXX_RTTI)
#endif
#ifdef __DEPRECATED
CPPTEST_PRINT(cpptest_define, __DEPRECATED)
#endif
#ifdef _GNU_SOURCE
CPPTEST_PRINT(cpptest_define, _GNU_SOURCE)
#endif
#ifdef __WCHAR_UNSIGNED__
CPPTEST_PRINT(cpptest_define, __WCHAR_UNSIGNED__)
#endif
#ifdef WIN32
CPPTEST_PRINT(cpptest_define, WIN32)
#endif
#ifdef WINNT
CPPTEST_PRINT(cpptest_define, WINNT)
#endif
#ifdef _CVI_C99_EXTENSIONS
CPPTEST_PRINT(cpptest_define, _CVI_C99_EXTENSIONS)
#endif
#ifdef _X86_
CPPTEST_PRINT(cpptest_define, _X86_)
#endif
#ifdef _CHAR16_TYPE__
CPPTEST_PRINT(cpptest_define, _CHAR16_TYPE__)
#endif
#ifdef _CHAR32_TYPE__
CPPTEST_PRINT(cpptest_define, _CHAR32_TYPE__)
#endif
#ifdef _CONSTANT_CFSTRINGS__
CPPTEST_PRINT(cpptest_define, _CONSTANT_CFSTRINGS__)
#endif
#ifdef __GNUC_STDC_INLINE__
CPPTEST_PRINT(cpptest_define, __GNUC_STDC_INLINE__)
#endif
#ifdef __INT8_TYPE__
CPPTEST_PRINT(cpptest_define, __INT8_TYPE__)
#endif
#ifdef __INT16_TYPE__
CPPTEST_PRINT(cpptest_define, __INT16_TYPE__)
#endif
#ifdef __INT32_TYPE__
CPPTEST_PRINT(cpptest_define, __INT32_TYPE__)
#endif
#ifdef __INT64_TYPE__
CPPTEST_PRINT(cpptest_define, __INT64_TYPE__)
#endif
#ifdef __INTMAX_WIDTH__
CPPTEST_PRINT(cpptest_define, __INTMAX_WIDTH__)
#endif
#ifdef __INTPTR_TYPE__
CPPTEST_PRINT(cpptest_define, __INTPTR_TYPE__)
#endif
#ifdef __INTPTR_WIDTH__
CPPTEST_PRINT(cpptest_define, __INTPTR_WIDTH__)
#endif
#ifdef __MSVCRT__
CPPTEST_PRINT(cpptest_define, __MSVCRT__)
#endif
#ifdef __NO_MATH_INLINES
CPPTEST_PRINT(cpptest_define, __NO_MATH_INLINES)
#endif
#ifdef __POINTER_WIDTH__
CPPTEST_PRINT(cpptest_define, __POINTER_WIDTH__)
#endif
#ifdef __PTRDIFF_WIDTH__
CPPTEST_PRINT(cpptest_define, __PTRDIFF_WIDTH__)
#endif
#ifdef __SIG_ATOMIC_WIDTH__
CPPTEST_PRINT(cpptest_define, __SIG_ATOMIC_WIDTH__)
#endif
#ifdef __SIZE_WIDTH__
CPPTEST_PRINT(cpptest_define, __SIZE_WIDTH__)
#endif
#ifdef __WCHAR_WIDTH__
CPPTEST_PRINT(cpptest_define, __WCHAR_WIDTH__)
#endif
#ifdef __WINT_WIDTH__
CPPTEST_PRINT(cpptest_define, __WINT_WIDTH__)
#endif
#ifdef __llvm__
CPPTEST_PRINT(cpptest_define, __llvm__)
#endif
#ifdef __nocona
CPPTEST_PRINT(cpptest_define, __nocona)
#endif
#ifdef __nocona__
CPPTEST_PRINT(cpptest_define, __nocona__)
#endif
#ifdef __tune_nocona__
CPPTEST_PRINT(cpptest_define, __tune_nocona__)
#endif
#ifdef _CVI_C99_EXTENSIONS_
CPPTEST_PRINT(cpptest_define, _CVI_C99_EXTENSIONS_)
#endif
#ifdef __ATOMIC_RELAXED
CPPTEST_PRINT(cpptest_define, __ATOMIC_RELAXED)
#endif
#ifdef __ATOMIC_CONSUME
CPPTEST_PRINT(cpptest_define, __ATOMIC_CONSUME)
#endif
#ifdef __ATOMIC_ACQUIRE
CPPTEST_PRINT(cpptest_define, __ATOMIC_ACQUIRE)
#endif
#ifdef __ATOMIC_RELEASE
CPPTEST_PRINT(cpptest_define, __ATOMIC_RELEASE)
#endif
#ifdef __ATOMIC_ACQ_REL
CPPTEST_PRINT(cpptest_define, __ATOMIC_ACQ_REL)
#endif
#ifdef __ATOMIC_SEQ_CST
CPPTEST_PRINT(cpptest_define, __ATOMIC_SEQ_CST)
#endif
#ifdef __CONSTANT_CFSTRINGS__
CPPTEST_PRINT(cpptest_define, __CONSTANT_CFSTRINGS__)
#endif
#ifdef __ORDER_LITTLE_ENDIAN__
CPPTEST_PRINT(cpptest_define, __ORDER_LITTLE_ENDIAN__)
#endif
#ifdef __ORDER_BIG_ENDIAN__
CPPTEST_PRINT(cpptest_define, __ORDER_BIG_ENDIAN__)
#endif
#ifdef __ORDER_PDP_ENDIAN__
CPPTEST_PRINT(cpptest_define, __ORDER_PDP_ENDIAN__)
#endif
#ifdef __BYTE_ORDER__
CPPTEST_PRINT(cpptest_define, __BYTE_ORDER__)
#endif
#ifdef __SIZE_MAX__
CPPTEST_PRINT(cpptest_define, __SIZE_MAX__)
#endif
#ifdef __GCC_ATOMIC_TEST_AND_SET_TRUEVAL
CPPTEST_PRINT(cpptest_define, __GCC_ATOMIC_TEST_AND_SET_TRUEVAL)
#endif
#ifdef __GCC_ATOMIC_BOOL_LOCK_FREE
CPPTEST_PRINT(cpptest_define, __GCC_ATOMIC_BOOL_LOCK_FREE)
#endif
#ifdef __GCC_ATOMIC_CHAR_LOCK_FREE
CPPTEST_PRINT(cpptest_define, __GCC_ATOMIC_CHAR_LOCK_FREE)
#endif
#ifdef __GCC_ATOMIC_CHAR16_T_LOCK_FREE
CPPTEST_PRINT(cpptest_define, __GCC_ATOMIC_CHAR16_T_LOCK_FREE)
#endif
#ifdef __GCC_ATOMIC_CHAR32_T_LOCK_FREE
CPPTEST_PRINT(cpptest_define, __GCC_ATOMIC_CHAR32_T_LOCK_FREE)
#endif
#ifdef __GCC_ATOMIC_WCHAR_T_LOCK_FREE
CPPTEST_PRINT(cpptest_define, __GCC_ATOMIC_WCHAR_T_LOCK_FREE)
#endif
#ifdef __GCC_ATOMIC_SHORT_LOCK_FREE
CPPTEST_PRINT(cpptest_define, __GCC_ATOMIC_SHORT_LOCK_FREE)
#endif
#ifdef __GCC_ATOMIC_INT_LOCK_FREE
CPPTEST_PRINT(cpptest_define, __GCC_ATOMIC_INT_LOCK_FREE)
#endif
#ifdef __GCC_ATOMIC_LONG_LOCK_FREE
CPPTEST_PRINT(cpptest_define, __GCC_ATOMIC_LONG_LOCK_FREE)
#endif
#ifdef __GCC_ATOMIC_LLONG_LOCK_FREE
CPPTEST_PRINT(cpptest_define, __GCC_ATOMIC_LLONG_LOCK_FREE)
#endif
#ifdef __GCC_ATOMIC_POINTER_LOCK_FREE
CPPTEST_PRINT(cpptest_define, __GCC_ATOMIC_POINTER_LOCK_FREE)
#endif
#ifdef __NO_INLINE__
CPPTEST_PRINT(cpptest_define, __NO_INLINE__)
#endif
#ifdef __tune_i386__
CPPTEST_PRINT(cpptest_define, __tune_i386__)
#endif
#ifdef __WINNT__
CPPTEST_PRINT(cpptest_define, __WINNT__)
#endif
#ifdef __ADI_LIBEH__
CPPTEST_PRINT(cpptest_define, __ADI_LIBEH__)
#endif
#ifdef _ADI_THREADS
CPPTEST_PRINT(cpptest_define, _ADI_THREADS)
#endif
#ifdef __ANALOG_EXTENSIONS__
CPPTEST_PRINT(cpptest_define, __ANALOG_EXTENSIONS__)
#endif
#ifdef __DOUBLES_ARE_FLOATS__
CPPTEST_PRINT(cpptest_define, __DOUBLES_ARE_FLOATS__)
#endif
#ifdef __ECC__
CPPTEST_PRINT(cpptest_define, __ECC__)
#endif
#ifdef __NO_BUILTIN
CPPTEST_PRINT(cpptest_define, __NO_BUILTIN)
#endif
#ifdef __SILICON_REVISION__
CPPTEST_PRINT(cpptest_define, __SILICON_REVISION__)
#endif
#ifdef __WORKAROUNDS_ENABLED
CPPTEST_PRINT(cpptest_define, __WORKAROUNDS_ENABLED)
#endif
#ifdef __HOSTNAME__
CPPTEST_PRINT(cpptest_define, __HOSTNAME__)
#endif
#ifdef __MACHINE__
CPPTEST_PRINT(cpptest_define, __MACHINE__)
#endif
#ifdef __SYSTEM__
CPPTEST_PRINT(cpptest_define, __SYSTEM__)
#endif
#ifdef __USERNAME__
CPPTEST_PRINT(cpptest_define, __USERNAME__)
#endif
#ifdef __GROUPNAME__
CPPTEST_PRINT(cpptest_define, __GROUPNAME__)
#endif
#ifdef __REALNAME__
CPPTEST_PRINT(cpptest_define, __REALNAME__)
#endif
#ifdef __2106x__
CPPTEST_PRINT(cpptest_define, __2106x__)
#endif
#ifdef __2116x__
CPPTEST_PRINT(cpptest_define, __2116x__)
#endif
#ifdef __2126x__
CPPTEST_PRINT(cpptest_define, __2126x__)
#endif
#ifdef __2136x__
CPPTEST_PRINT(cpptest_define, __2136x__)
#endif
#ifdef __ADSP21000__
CPPTEST_PRINT(cpptest_define, __ADSP21000__)
#endif
#ifdef __ADSP21020__
CPPTEST_PRINT(cpptest_define, __ADSP21020__)
#endif
#ifdef __ADSP21060__
CPPTEST_PRINT(cpptest_define, __ADSP21060__)
#endif
#ifdef __ADSP21061__
CPPTEST_PRINT(cpptest_define, __ADSP21061__)
#endif
#ifdef __ADSP21062__
CPPTEST_PRINT(cpptest_define, __ADSP21062__)
#endif
#ifdef __ADSP21065L__
CPPTEST_PRINT(cpptest_define, __ADSP21065L__)
#endif
#ifdef __ADSP21160__
CPPTEST_PRINT(cpptest_define, __ADSP21160__)
#endif
#ifdef __ADSP21161__
CPPTEST_PRINT(cpptest_define, __ADSP21161__)
#endif
#ifdef __ADSP21261__
CPPTEST_PRINT(cpptest_define, __ADSP21261__)
#endif
#ifdef __ADSP21262__
CPPTEST_PRINT(cpptest_define, __ADSP21262__)
#endif
#ifdef __ADSP21266__
CPPTEST_PRINT(cpptest_define, __ADSP21266__)
#endif
#ifdef __ADSP21267__
CPPTEST_PRINT(cpptest_define, __ADSP21267__)
#endif
#ifdef __ADSP21363__
CPPTEST_PRINT(cpptest_define, __ADSP21363__)
#endif
#ifdef __ADSP21364__
CPPTEST_PRINT(cpptest_define, __ADSP21364__)
#endif
#ifdef __ADSP21365__
CPPTEST_PRINT(cpptest_define, __ADSP21365__)
#endif
#ifdef _NO_LONGLONG
CPPTEST_PRINT(cpptest_define, _NO_LONGLONG)
#endif
#ifdef __ADSPTS__
CPPTEST_PRINT(cpptest_define, __ADSPTS__)
#endif
#ifdef __ADSPTS101__
CPPTEST_PRINT(cpptest_define, __ADSPTS101__)
#endif
#ifdef __ADSPTS201__
CPPTEST_PRINT(cpptest_define, __ADSPTS201__)
#endif
#ifdef __ADSPTS202__
CPPTEST_PRINT(cpptest_define, __ADSPTS202__)
#endif
#ifdef __ADSPTS203__
CPPTEST_PRINT(cpptest_define, __ADSPTS203__)
#endif
#ifdef __ADSPTS20x__
CPPTEST_PRINT(cpptest_define, __ADSPTS20x__)
#endif
#ifdef __TS_BYTE_ADDRESS
CPPTEST_PRINT(cpptest_define, __TS_BYTE_ADDRESS)
#endif
#ifdef __ARM_64BIT_STATE
CPPTEST_PRINT(cpptest_define, __ARM_64BIT_STATE)
#endif
#ifdef __ARM_ALIGN_MAX_STACK_PWR
CPPTEST_PRINT(cpptest_define, __ARM_ALIGN_MAX_STACK_PWR)
#endif
#ifdef __ARM_ARCH_EXT_IDIV__
CPPTEST_PRINT(cpptest_define, __ARM_ARCH_EXT_IDIV__)
#endif
#ifdef __ARM_ARCH_ISA_A64
CPPTEST_PRINT(cpptest_define, __ARM_ARCH_ISA_A64)
#endif
#ifdef __ARM_FEATURE_CLZ
CPPTEST_PRINT(cpptest_define, __ARM_FEATURE_CLZ)
#endif
#ifdef __ARM_FEATURE_CRC32
CPPTEST_PRINT(cpptest_define, __ARM_FEATURE_CRC32)
#endif
#ifdef __ARM_FEATURE_CRYPTO
CPPTEST_PRINT(cpptest_define, __ARM_FEATURE_CRYPTO)
#endif
#ifdef __ARM_FEATURE_DIRECTED_ROUNDING
CPPTEST_PRINT(cpptest_define, __ARM_FEATURE_DIRECTED_ROUNDING)
#endif
#ifdef __ARM_FEATURE_FMA
CPPTEST_PRINT(cpptest_define, __ARM_FEATURE_FMA)
#endif
#ifdef __ARM_FEATURE_NUMERIC_MAXMIN
CPPTEST_PRINT(cpptest_define, __ARM_FEATURE_NUMERIC_MAXMIN)
#endif
#ifdef __ARM_FEATURE_QBIT
CPPTEST_PRINT(cpptest_define, __ARM_FEATURE_QBIT)
#endif
#ifdef __ARM_FEATURE_SAT
CPPTEST_PRINT(cpptest_define, __ARM_FEATURE_SAT)
#endif
#ifdef __ARM_FEATURE_SIMD32
CPPTEST_PRINT(cpptest_define, __ARM_FEATURE_SIMD32)
#endif
#ifdef __ARM_FEATURE_UNALIGNED
CPPTEST_PRINT(cpptest_define, __ARM_FEATURE_UNALIGNED)
#endif
#ifdef __ARM_FP
CPPTEST_PRINT(cpptest_define, __ARM_FP)
#endif
#ifdef __ARM_FP_FAST
CPPTEST_PRINT(cpptest_define, __ARM_FP_FAST)
#endif
#ifdef __ARM_NEON
CPPTEST_PRINT(cpptest_define, __ARM_NEON)
#endif
#ifdef __ARM_NEON_FP
CPPTEST_PRINT(cpptest_define, __ARM_NEON_FP)
#endif
#ifdef __ARM_PCS
CPPTEST_PRINT(cpptest_define, __ARM_PCS)
#endif
#ifdef __ARM_PCS_VFP
CPPTEST_PRINT(cpptest_define, __ARM_PCS_VFP)
#endif
#ifdef __ARM_SIZEOF_MINIMAL_ENUM
CPPTEST_PRINT(cpptest_define, __ARM_SIZEOF_MINIMAL_ENUM)
#endif
#ifdef __ARM_SIZEOF_WCHAR_T
CPPTEST_PRINT(cpptest_define, __ARM_SIZEOF_WCHAR_T)
#endif
#ifdef __HEXAGON_ARCH__
CPPTEST_PRINT(cpptest_define, __HEXAGON_ARCH__)
#endif
#ifdef __HEXAGON_PHYSICAL_SLOTS__
CPPTEST_PRINT(cpptest_define, __HEXAGON_PHYSICAL_SLOTS__)
#endif
#ifdef __HEXAGON_V68__
CPPTEST_PRINT(cpptest_define, __HEXAGON_V68__)
#endif
#ifdef __HEXMSGABI_3_SUPPORTED__
CPPTEST_PRINT(cpptest_define, __HEXMSGABI_3_SUPPORTED__)
#endif
#ifdef __ILP32
CPPTEST_PRINT(cpptest_define, __ILP32)
#endif
#ifdef __hexagon__
CPPTEST_PRINT(cpptest_define, __hexagon__)
#endif
#ifdef __qdsp6__
CPPTEST_PRINT(cpptest_define, __qdsp6__)
#endif
#ifdef __unix__
CPPTEST_PRINT(cpptest_define, __unix__)
#endif
#ifdef __pic__
CPPTEST_PRINT(cpptest_define, __pic__)
#endif
#ifdef __PIC__
CPPTEST_PRINT(cpptest_define, __PIC__)
#endif
#ifdef __pie__
CPPTEST_PRINT(cpptest_define, __pie__)
#endif
#ifdef __PIE__
CPPTEST_PRINT(cpptest_define, __PIE__)
#endif
#ifdef __ELF__
CPPTEST_PRINT(cpptest_define, __ELF__)
#endif
#ifdef __USER_LABEL_PREFIX__
CPPTEST_PRINT(cpptest_define, __USER_LABEL_PREFIX__)
#endif
#ifdef _LP64
CPPTEST_PRINT(cpptest_define, _LP64)
#endif
#ifdef __LP64__
CPPTEST_PRINT(cpptest_define, __LP64__)
#endif
#ifdef __BOOL_WIDTH__
CPPTEST_PRINT(cpptest_define, __BOOL_WIDTH__)
#endif
#ifdef __DBL_HAS_INFINITY__
CPPTEST_PRINT(cpptest_define, __DBL_HAS_INFINITY__)
#endif
#ifdef __DBL_HAS_QUIET_NAN__
CPPTEST_PRINT(cpptest_define, __DBL_HAS_QUIET_NAN__)
#endif
#ifdef __DBL_MANT_DIG__
CPPTEST_PRINT(cpptest_define, __DBL_MANT_DIG__)
#endif
#ifdef __DBL_MAX_10_EXP__
CPPTEST_PRINT(cpptest_define, __DBL_MAX_10_EXP__)
#endif
#ifdef __DBL_MAX_EXP__
CPPTEST_PRINT(cpptest_define, __DBL_MAX_EXP__)
#endif
#ifdef __DBL_MAX__
CPPTEST_PRINT(cpptest_define, __DBL_MAX__)
#endif
#ifdef __DBL_MIN_10_EXP__
CPPTEST_PRINT(cpptest_define, __DBL_MIN_10_EXP__)
#endif
#ifdef __DBL_MIN_EXP__
CPPTEST_PRINT(cpptest_define, __DBL_MIN_EXP__)
#endif
#ifdef __DBL_MIN__
CPPTEST_PRINT(cpptest_define, __DBL_MIN__)
#endif
#ifdef __DECIMAL_DIG__
CPPTEST_PRINT(cpptest_define, __DECIMAL_DIG__)
#endif
#ifdef __FINITE_MATH_ONLY__
CPPTEST_PRINT(cpptest_define, __FINITE_MATH_ONLY__)
#endif
#ifdef __FLT16_DECIMAL_DIG__
CPPTEST_PRINT(cpptest_define, __FLT16_DECIMAL_DIG__)
#endif
#ifdef __FLT16_DENORM_MIN__
CPPTEST_PRINT(cpptest_define, __FLT16_DENORM_MIN__)
#endif
#ifdef __FLT16_DIG__
CPPTEST_PRINT(cpptest_define, __FLT16_DIG__)
#endif
#ifdef __FLT16_EPSILON__
CPPTEST_PRINT(cpptest_define, __FLT16_EPSILON__)
#endif
#ifdef __FLT16_HAS_DENORM__
CPPTEST_PRINT(cpptest_define, __FLT16_HAS_DENORM__)
#endif
#ifdef __FLT16_HAS_INFINITY__
CPPTEST_PRINT(cpptest_define, __FLT16_HAS_INFINITY__)
#endif
#ifdef __FLT16_HAS_QUIET_NAN__
CPPTEST_PRINT(cpptest_define, __FLT16_HAS_QUIET_NAN__)
#endif
#ifdef __FLT16_MANT_DIG__
CPPTEST_PRINT(cpptest_define, __FLT16_MANT_DIG__)
#endif
#ifdef __FLT16_MAX_10_EXP__
CPPTEST_PRINT(cpptest_define, __FLT16_MAX_10_EXP__)
#endif
#ifdef __FLT16_MAX_EXP__
CPPTEST_PRINT(cpptest_define, __FLT16_MAX_EXP__)
#endif
#ifdef __FLT16_MAX__
CPPTEST_PRINT(cpptest_define, __FLT16_MAX__)
#endif
#ifdef __FLT16_MIN_10_EXP__
CPPTEST_PRINT(cpptest_define, __FLT16_MIN_10_EXP__)
#endif
#ifdef __FLT16_MIN_EXP__
CPPTEST_PRINT(cpptest_define, __FLT16_MIN_EXP__)
#endif
#ifdef __FLT16_MIN__
CPPTEST_PRINT(cpptest_define, __FLT16_MIN__)
#endif
#ifdef __FLT_DENORM_MIN__
CPPTEST_PRINT(cpptest_define, __FLT_DENORM_MIN__)
#endif
#ifdef __FLT_DIG__
CPPTEST_PRINT(cpptest_define, __FLT_DIG__)
#endif
#ifdef __FLT_EPSILON__
CPPTEST_PRINT(cpptest_define, __FLT_EPSILON__)
#endif
#ifdef __FLT_HAS_INFINITY__
CPPTEST_PRINT(cpptest_define, __FLT_HAS_INFINITY__)
#endif
#ifdef __FLT_HAS_QUIET_NAN__
CPPTEST_PRINT(cpptest_define, __FLT_HAS_QUIET_NAN__)
#endif
#ifdef __FLT_MANT_DIG__
CPPTEST_PRINT(cpptest_define, __FLT_MANT_DIG__)
#endif
#ifdef __FLT_MAX_10_EXP__
CPPTEST_PRINT(cpptest_define, __FLT_MAX_10_EXP__)
#endif
#ifdef __FLT_MAX_EXP__
CPPTEST_PRINT(cpptest_define, __FLT_MAX_EXP__)
#endif
#ifdef __FLT_MAX__
CPPTEST_PRINT(cpptest_define, __FLT_MAX__)
#endif
#ifdef __FLT_MIN_10_EXP__
CPPTEST_PRINT(cpptest_define, __FLT_MIN_10_EXP__)
#endif
#ifdef __FLT_MIN_EXP__
CPPTEST_PRINT(cpptest_define, __FLT_MIN_EXP__)
#endif
#ifdef __FLT_MIN__
CPPTEST_PRINT(cpptest_define, __FLT_MIN__)
#endif
#ifdef __FLT_RADIX__
CPPTEST_PRINT(cpptest_define, __FLT_RADIX__)
#endif
#ifdef __GCC_ASM_FLAG_OUTPUTS__
CPPTEST_PRINT(cpptest_define, __GCC_ASM_FLAG_OUTPUTS__)
#endif
#ifdef __GCC_HAVE_DWARF2_CFI_ASM
CPPTEST_PRINT(cpptest_define, __GCC_HAVE_DWARF2_CFI_ASM)
#endif
#ifdef __GNUC_PATCHLEVEL__
CPPTEST_PRINT(cpptest_define, __GNUC_PATCHLEVEL__)
#endif
#ifdef __GXX_ABI_VERSION
CPPTEST_PRINT(cpptest_define, __GXX_ABI_VERSION)
#endif
#ifdef __INT_FAST16_WIDTH__
CPPTEST_PRINT(cpptest_define, __INT_FAST16_WIDTH__)
#endif
#ifdef __INT_FAST32_WIDTH__
CPPTEST_PRINT(cpptest_define, __INT_FAST32_WIDTH__)
#endif
#ifdef __INT_FAST64_WIDTH__
CPPTEST_PRINT(cpptest_define, __INT_FAST64_WIDTH__)
#endif
#ifdef __INT_FAST8_WIDTH__
CPPTEST_PRINT(cpptest_define, __INT_FAST8_WIDTH__)
#endif
#ifdef __INT_LEAST16_WIDTH__
CPPTEST_PRINT(cpptest_define, __INT_LEAST16_WIDTH__)
#endif
#ifdef __INT_LEAST32_WIDTH__
CPPTEST_PRINT(cpptest_define, __INT_LEAST32_WIDTH__)
#endif
#ifdef __INT_LEAST64_WIDTH__
CPPTEST_PRINT(cpptest_define, __INT_LEAST64_WIDTH__)
#endif
#ifdef __INT_LEAST8_WIDTH__
CPPTEST_PRINT(cpptest_define, __INT_LEAST8_WIDTH__)
#endif
#ifdef __INT_MAX__
CPPTEST_PRINT(cpptest_define, __INT_MAX__)
#endif
#ifdef __INT_WIDTH__
CPPTEST_PRINT(cpptest_define, __INT_WIDTH__)
#endif
#ifdef __LDBL_DENORM_MIN__
CPPTEST_PRINT(cpptest_define, __LDBL_DENORM_MIN__)
#endif
#ifdef __LDBL_DIG__
CPPTEST_PRINT(cpptest_define, __LDBL_DIG__)
#endif
#ifdef __LDBL_EPSILON__
CPPTEST_PRINT(cpptest_define, __LDBL_EPSILON__)
#endif
#ifdef __LDBL_HAS_INFINITY__
CPPTEST_PRINT(cpptest_define, __LDBL_HAS_INFINITY__)
#endif
#ifdef __LDBL_HAS_QUIET_NAN__
CPPTEST_PRINT(cpptest_define, __LDBL_HAS_QUIET_NAN__)
#endif
#ifdef __LDBL_MANT_DIG__
CPPTEST_PRINT(cpptest_define, __LDBL_MANT_DIG__)
#endif
#ifdef __LDBL_MAX_10_EXP__
CPPTEST_PRINT(cpptest_define, __LDBL_MAX_10_EXP__)
#endif
#ifdef __LDBL_MAX_EXP__
CPPTEST_PRINT(cpptest_define, __LDBL_MAX_EXP__)
#endif
#ifdef __LDBL_MAX__
CPPTEST_PRINT(cpptest_define, __LDBL_MAX__)
#endif
#ifdef __LDBL_MIN_10_EXP__
CPPTEST_PRINT(cpptest_define, __LDBL_MIN_10_EXP__)
#endif
#ifdef __LDBL_MIN_EXP__
CPPTEST_PRINT(cpptest_define, __LDBL_MIN_EXP__)
#endif
#ifdef __LDBL_MIN__
CPPTEST_PRINT(cpptest_define, __LDBL_MIN__)
#endif
#ifdef __LLONG_WIDTH__
CPPTEST_PRINT(cpptest_define, __LLONG_WIDTH__)
#endif
#ifdef __LONG_LONG_MAX__
CPPTEST_PRINT(cpptest_define, __LONG_LONG_MAX__)
#endif
#ifdef __LONG_MAX__
CPPTEST_PRINT(cpptest_define, __LONG_MAX__)
#endif
#ifdef __LONG_WIDTH__
CPPTEST_PRINT(cpptest_define, __LONG_WIDTH__)
#endif
#ifdef __OPENCL_MEMORY_SCOPE_ALL_SVM_DEVICES
CPPTEST_PRINT(cpptest_define, __OPENCL_MEMORY_SCOPE_ALL_SVM_DEVICES)
#endif
#ifdef __OPENCL_MEMORY_SCOPE_DEVICE
CPPTEST_PRINT(cpptest_define, __OPENCL_MEMORY_SCOPE_DEVICE)
#endif
#ifdef __OPENCL_MEMORY_SCOPE_SUB_GROUP
CPPTEST_PRINT(cpptest_define, __OPENCL_MEMORY_SCOPE_SUB_GROUP)
#endif
#ifdef __OPENCL_MEMORY_SCOPE_WORK_GROUP
CPPTEST_PRINT(cpptest_define, __OPENCL_MEMORY_SCOPE_WORK_GROUP)
#endif
#ifdef __OPENCL_MEMORY_SCOPE_WORK_ITEM
CPPTEST_PRINT(cpptest_define, __OPENCL_MEMORY_SCOPE_WORK_ITEM)
#endif
#ifdef __PTRDIFF_TYPE__
CPPTEST_PRINT(cpptest_define, __PTRDIFF_TYPE__)
#endif
#ifdef __SIZE_TYPE__
CPPTEST_PRINT(cpptest_define, __SIZE_TYPE__)
#endif
#ifdef __WCHAR_MAX__
CPPTEST_PRINT(cpptest_define, __WCHAR_MAX__)
#endif
#ifdef __WCHAR_TYPE__
CPPTEST_PRINT(cpptest_define, __WCHAR_TYPE__)
#endif
#ifdef __WINT_MAX__
CPPTEST_PRINT(cpptest_define, __WINT_MAX__)
#endif
#ifdef __WINT_TYPE__
CPPTEST_PRINT(cpptest_define, __WINT_TYPE__)
#endif
#ifdef __code_model_small__
CPPTEST_PRINT(cpptest_define, __code_model_small__)
#endif
#ifdef __cpp_constexpr_in_decltype
CPPTEST_PRINT(cpptest_define, __cpp_constexpr_in_decltype)
#endif
#ifdef __cpp_impl_destroying_delete
CPPTEST_PRINT(cpptest_define, __cpp_impl_destroying_delete)
#endif
#ifdef PPC
CPPTEST_PRINT(cpptest_define, PPC)
#endif
#ifdef _ARCH_PPC
CPPTEST_PRINT(cpptest_define, _ARCH_PPC)
#endif
#ifdef _Bool
CPPTEST_PRINT(cpptest_define, _Bool)
#endif
#ifdef _CALL_SYSV
CPPTEST_PRINT(cpptest_define, _CALL_SYSV)
#endif
#ifdef _STDC_PREDEF_H
CPPTEST_PRINT(cpptest_define, _STDC_PREDEF_H)
#endif
#ifdef __ATOMIC_HLE_ACQUIRE
CPPTEST_PRINT(cpptest_define, __ATOMIC_HLE_ACQUIRE)
#endif
#ifdef __ATOMIC_HLE_RELEASE
CPPTEST_PRINT(cpptest_define, __ATOMIC_HLE_RELEASE)
#endif
#ifdef __BFLT16_DECIMAL_DIG__
CPPTEST_PRINT(cpptest_define, __BFLT16_DECIMAL_DIG__)
#endif
#ifdef __BFLT16_DENORM_MIN__
CPPTEST_PRINT(cpptest_define, __BFLT16_DENORM_MIN__)
#endif
#ifdef __BFLT16_DIG__
CPPTEST_PRINT(cpptest_define, __BFLT16_DIG__)
#endif
#ifdef __BFLT16_EPSILON__
CPPTEST_PRINT(cpptest_define, __BFLT16_EPSILON__)
#endif
#ifdef __BFLT16_HAS_DENORM__
CPPTEST_PRINT(cpptest_define, __BFLT16_HAS_DENORM__)
#endif
#ifdef __BFLT16_HAS_INFINITY__
CPPTEST_PRINT(cpptest_define, __BFLT16_HAS_INFINITY__)
#endif
#ifdef __BFLT16_HAS_QUIET_NAN__
CPPTEST_PRINT(cpptest_define, __BFLT16_HAS_QUIET_NAN__)
#endif
#ifdef __BFLT16_IS_IEC_60559__
CPPTEST_PRINT(cpptest_define, __BFLT16_IS_IEC_60559__)
#endif
#ifdef __BFLT16_MANT_DIG__
CPPTEST_PRINT(cpptest_define, __BFLT16_MANT_DIG__)
#endif
#ifdef __BFLT16_MAX_10_EXP__
CPPTEST_PRINT(cpptest_define, __BFLT16_MAX_10_EXP__)
#endif
#ifdef __BFLT16_MAX_EXP__
CPPTEST_PRINT(cpptest_define, __BFLT16_MAX_EXP__)
#endif
#ifdef __BFLT16_MAX__
CPPTEST_PRINT(cpptest_define, __BFLT16_MAX__)
#endif
#ifdef __BFLT16_MIN_10_EXP__
CPPTEST_PRINT(cpptest_define, __BFLT16_MIN_10_EXP__)
#endif
#ifdef __BFLT16_MIN_EXP__
CPPTEST_PRINT(cpptest_define, __BFLT16_MIN_EXP__)
#endif
#ifdef __BFLT16_MIN__
CPPTEST_PRINT(cpptest_define, __BFLT16_MIN__)
#endif
#ifdef __BFLT16_NORM_MAX__
CPPTEST_PRINT(cpptest_define, __BFLT16_NORM_MAX__)
#endif
#ifdef __BIGGEST_ALIGNMENT__
CPPTEST_PRINT(cpptest_define, __BIGGEST_ALIGNMENT__)
#endif
#ifdef __BUILTIN_CPU_SUPPORTS__
CPPTEST_PRINT(cpptest_define, __BUILTIN_CPU_SUPPORTS__)
#endif
#ifdef __CET__
CPPTEST_PRINT(cpptest_define, __CET__)
#endif
#ifdef __CHAR16_TYPE__
CPPTEST_PRINT(cpptest_define, __CHAR16_TYPE__)
#endif
#ifdef __CHAR32_TYPE__
CPPTEST_PRINT(cpptest_define, __CHAR32_TYPE__)
#endif
#ifdef __DBL_DECIMAL_DIG__
CPPTEST_PRINT(cpptest_define, __DBL_DECIMAL_DIG__)
#endif
#ifdef __DBL_DENORM_MIN__
CPPTEST_PRINT(cpptest_define, __DBL_DENORM_MIN__)
#endif
#ifdef __DBL_DIG__
CPPTEST_PRINT(cpptest_define, __DBL_DIG__)
#endif
#ifdef __DBL_EPSILON__
CPPTEST_PRINT(cpptest_define, __DBL_EPSILON__)
#endif
#ifdef __DBL_IS_IEC_60559__
CPPTEST_PRINT(cpptest_define, __DBL_IS_IEC_60559__)
#endif
#ifdef __DBL_NORM_MAX__
CPPTEST_PRINT(cpptest_define, __DBL_NORM_MAX__)
#endif
#ifdef __DEC128_SUBNORMAL_MIN__
CPPTEST_PRINT(cpptest_define, __DEC128_SUBNORMAL_MIN__)
#endif
#ifdef __DEC32_SUBNORMAL_MIN__
CPPTEST_PRINT(cpptest_define, __DEC32_SUBNORMAL_MIN__)
#endif
#ifdef __DEC64_SUBNORMAL_MIN__
CPPTEST_PRINT(cpptest_define, __DEC64_SUBNORMAL_MIN__)
#endif
#ifdef __DECIMAL_BID_FORMAT__
CPPTEST_PRINT(cpptest_define, __DECIMAL_BID_FORMAT__)
#endif
#ifdef __FLOAT_WORD_ORDER__
CPPTEST_PRINT(cpptest_define, __FLOAT_WORD_ORDER__)
#endif
#ifdef __FLT128_DECIMAL_DIG__
CPPTEST_PRINT(cpptest_define, __FLT128_DECIMAL_DIG__)
#endif
#ifdef __FLT128_DENORM_MIN__
CPPTEST_PRINT(cpptest_define, __FLT128_DENORM_MIN__)
#endif
#ifdef __FLT128_DIG__
CPPTEST_PRINT(cpptest_define, __FLT128_DIG__)
#endif
#ifdef __FLT128_EPSILON__
CPPTEST_PRINT(cpptest_define, __FLT128_EPSILON__)
#endif
#ifdef __FLT128_HAS_DENORM__
CPPTEST_PRINT(cpptest_define, __FLT128_HAS_DENORM__)
#endif
#ifdef __FLT128_HAS_INFINITY__
CPPTEST_PRINT(cpptest_define, __FLT128_HAS_INFINITY__)
#endif
#ifdef __FLT128_HAS_QUIET_NAN__
CPPTEST_PRINT(cpptest_define, __FLT128_HAS_QUIET_NAN__)
#endif
#ifdef __FLT128_IS_IEC_60559__
CPPTEST_PRINT(cpptest_define, __FLT128_IS_IEC_60559__)
#endif
#ifdef __FLT128_MANT_DIG__
CPPTEST_PRINT(cpptest_define, __FLT128_MANT_DIG__)
#endif
#ifdef __FLT128_MAX_10_EXP__
CPPTEST_PRINT(cpptest_define, __FLT128_MAX_10_EXP__)
#endif
#ifdef __FLT128_MAX_EXP__
CPPTEST_PRINT(cpptest_define, __FLT128_MAX_EXP__)
#endif
#ifdef __FLT128_MAX__
CPPTEST_PRINT(cpptest_define, __FLT128_MAX__)
#endif
#ifdef __FLT128_MIN_10_EXP__
CPPTEST_PRINT(cpptest_define, __FLT128_MIN_10_EXP__)
#endif
#ifdef __FLT128_MIN_EXP__
CPPTEST_PRINT(cpptest_define, __FLT128_MIN_EXP__)
#endif
#ifdef __FLT128_MIN__
CPPTEST_PRINT(cpptest_define, __FLT128_MIN__)
#endif
#ifdef __FLT128_NORM_MAX__
CPPTEST_PRINT(cpptest_define, __FLT128_NORM_MAX__)
#endif
#ifdef __FLT16_IS_IEC_60559__
CPPTEST_PRINT(cpptest_define, __FLT16_IS_IEC_60559__)
#endif
#ifdef __FLT16_NORM_MAX__
CPPTEST_PRINT(cpptest_define, __FLT16_NORM_MAX__)
#endif
#ifdef __FLT32X_DECIMAL_DIG__
CPPTEST_PRINT(cpptest_define, __FLT32X_DECIMAL_DIG__)
#endif
#ifdef __FLT32X_DENORM_MIN__
CPPTEST_PRINT(cpptest_define, __FLT32X_DENORM_MIN__)
#endif
#ifdef __FLT32X_DIG__
CPPTEST_PRINT(cpptest_define, __FLT32X_DIG__)
#endif
#ifdef __FLT32X_EPSILON__
CPPTEST_PRINT(cpptest_define, __FLT32X_EPSILON__)
#endif
#ifdef __FLT32X_HAS_DENORM__
CPPTEST_PRINT(cpptest_define, __FLT32X_HAS_DENORM__)
#endif
#ifdef __FLT32X_HAS_INFINITY__
CPPTEST_PRINT(cpptest_define, __FLT32X_HAS_INFINITY__)
#endif
#ifdef __FLT32X_HAS_QUIET_NAN__
CPPTEST_PRINT(cpptest_define, __FLT32X_HAS_QUIET_NAN__)
#endif
#ifdef __FLT32X_IS_IEC_60559__
CPPTEST_PRINT(cpptest_define, __FLT32X_IS_IEC_60559__)
#endif
#ifdef __FLT32X_MANT_DIG__
CPPTEST_PRINT(cpptest_define, __FLT32X_MANT_DIG__)
#endif
#ifdef __FLT32X_MAX_10_EXP__
CPPTEST_PRINT(cpptest_define, __FLT32X_MAX_10_EXP__)
#endif
#ifdef __FLT32X_MAX_EXP__
CPPTEST_PRINT(cpptest_define, __FLT32X_MAX_EXP__)
#endif
#ifdef __FLT32X_MAX__
CPPTEST_PRINT(cpptest_define, __FLT32X_MAX__)
#endif
#ifdef __FLT32X_MIN_10_EXP__
CPPTEST_PRINT(cpptest_define, __FLT32X_MIN_10_EXP__)
#endif
#ifdef __FLT32X_MIN_EXP__
CPPTEST_PRINT(cpptest_define, __FLT32X_MIN_EXP__)
#endif
#ifdef __FLT32X_MIN__
CPPTEST_PRINT(cpptest_define, __FLT32X_MIN__)
#endif
#ifdef __FLT32X_NORM_MAX__
CPPTEST_PRINT(cpptest_define, __FLT32X_NORM_MAX__)
#endif
#ifdef __FLT32_DECIMAL_DIG__
CPPTEST_PRINT(cpptest_define, __FLT32_DECIMAL_DIG__)
#endif
#ifdef __FLT32_DENORM_MIN__
CPPTEST_PRINT(cpptest_define, __FLT32_DENORM_MIN__)
#endif
#ifdef __FLT32_DIG__
CPPTEST_PRINT(cpptest_define, __FLT32_DIG__)
#endif
#ifdef __FLT32_EPSILON__
CPPTEST_PRINT(cpptest_define, __FLT32_EPSILON__)
#endif
#ifdef __FLT32_HAS_DENORM__
CPPTEST_PRINT(cpptest_define, __FLT32_HAS_DENORM__)
#endif
#ifdef __FLT32_HAS_INFINITY__
CPPTEST_PRINT(cpptest_define, __FLT32_HAS_INFINITY__)
#endif
#ifdef __FLT32_HAS_QUIET_NAN__
CPPTEST_PRINT(cpptest_define, __FLT32_HAS_QUIET_NAN__)
#endif
#ifdef __FLT32_IS_IEC_60559__
CPPTEST_PRINT(cpptest_define, __FLT32_IS_IEC_60559__)
#endif
#ifdef __FLT32_MANT_DIG__
CPPTEST_PRINT(cpptest_define, __FLT32_MANT_DIG__)
#endif
#ifdef __FLT32_MAX_10_EXP__
CPPTEST_PRINT(cpptest_define, __FLT32_MAX_10_EXP__)
#endif
#ifdef __FLT32_MAX_EXP__
CPPTEST_PRINT(cpptest_define, __FLT32_MAX_EXP__)
#endif
#ifdef __FLT32_MAX__
CPPTEST_PRINT(cpptest_define, __FLT32_MAX__)
#endif
#ifdef __FLT32_MIN_10_EXP__
CPPTEST_PRINT(cpptest_define, __FLT32_MIN_10_EXP__)
#endif
#ifdef __FLT32_MIN_EXP__
CPPTEST_PRINT(cpptest_define, __FLT32_MIN_EXP__)
#endif
#ifdef __FLT32_MIN__
CPPTEST_PRINT(cpptest_define, __FLT32_MIN__)
#endif
#ifdef __FLT32_NORM_MAX__
CPPTEST_PRINT(cpptest_define, __FLT32_NORM_MAX__)
#endif
#ifdef __FLT64X_DECIMAL_DIG__
CPPTEST_PRINT(cpptest_define, __FLT64X_DECIMAL_DIG__)
#endif
#ifdef __FLT64X_DENORM_MIN__
CPPTEST_PRINT(cpptest_define, __FLT64X_DENORM_MIN__)
#endif
#ifdef __FLT64X_DIG__
CPPTEST_PRINT(cpptest_define, __FLT64X_DIG__)
#endif
#ifdef __FLT64X_EPSILON__
CPPTEST_PRINT(cpptest_define, __FLT64X_EPSILON__)
#endif
#ifdef __FLT64X_HAS_DENORM__
CPPTEST_PRINT(cpptest_define, __FLT64X_HAS_DENORM__)
#endif
#ifdef __FLT64X_HAS_INFINITY__
CPPTEST_PRINT(cpptest_define, __FLT64X_HAS_INFINITY__)
#endif
#ifdef __FLT64X_HAS_QUIET_NAN__
CPPTEST_PRINT(cpptest_define, __FLT64X_HAS_QUIET_NAN__)
#endif
#ifdef __FLT64X_IS_IEC_60559__
CPPTEST_PRINT(cpptest_define, __FLT64X_IS_IEC_60559__)
#endif
#ifdef __FLT64X_MANT_DIG__
CPPTEST_PRINT(cpptest_define, __FLT64X_MANT_DIG__)
#endif
#ifdef __FLT64X_MAX_10_EXP__
CPPTEST_PRINT(cpptest_define, __FLT64X_MAX_10_EXP__)
#endif
#ifdef __FLT64X_MAX_EXP__
CPPTEST_PRINT(cpptest_define, __FLT64X_MAX_EXP__)
#endif
#ifdef __FLT64X_MAX__
CPPTEST_PRINT(cpptest_define, __FLT64X_MAX__)
#endif
#ifdef __FLT64X_MIN_10_EXP__
CPPTEST_PRINT(cpptest_define, __FLT64X_MIN_10_EXP__)
#endif
#ifdef __FLT64X_MIN_EXP__
CPPTEST_PRINT(cpptest_define, __FLT64X_MIN_EXP__)
#endif
#ifdef __FLT64X_MIN__
CPPTEST_PRINT(cpptest_define, __FLT64X_MIN__)
#endif
#ifdef __FLT64X_NORM_MAX__
CPPTEST_PRINT(cpptest_define, __FLT64X_NORM_MAX__)
#endif
#ifdef __FLT64_DECIMAL_DIG__
CPPTEST_PRINT(cpptest_define, __FLT64_DECIMAL_DIG__)
#endif
#ifdef __FLT64_DENORM_MIN__
CPPTEST_PRINT(cpptest_define, __FLT64_DENORM_MIN__)
#endif
#ifdef __FLT64_DIG__
CPPTEST_PRINT(cpptest_define, __FLT64_DIG__)
#endif
#ifdef __FLT64_EPSILON__
CPPTEST_PRINT(cpptest_define, __FLT64_EPSILON__)
#endif
#ifdef __FLT64_HAS_DENORM__
CPPTEST_PRINT(cpptest_define, __FLT64_HAS_DENORM__)
#endif
#ifdef __FLT64_HAS_INFINITY__
CPPTEST_PRINT(cpptest_define, __FLT64_HAS_INFINITY__)
#endif
#ifdef __FLT64_HAS_QUIET_NAN__
CPPTEST_PRINT(cpptest_define, __FLT64_HAS_QUIET_NAN__)
#endif
#ifdef __FLT64_IS_IEC_60559__
CPPTEST_PRINT(cpptest_define, __FLT64_IS_IEC_60559__)
#endif
#ifdef __FLT64_MANT_DIG__
CPPTEST_PRINT(cpptest_define, __FLT64_MANT_DIG__)
#endif
#ifdef __FLT64_MAX_10_EXP__
CPPTEST_PRINT(cpptest_define, __FLT64_MAX_10_EXP__)
#endif
#ifdef __FLT64_MAX_EXP__
CPPTEST_PRINT(cpptest_define, __FLT64_MAX_EXP__)
#endif
#ifdef __FLT64_MAX__
CPPTEST_PRINT(cpptest_define, __FLT64_MAX__)
#endif
#ifdef __FLT64_MIN_10_EXP__
CPPTEST_PRINT(cpptest_define, __FLT64_MIN_10_EXP__)
#endif
#ifdef __FLT64_MIN_EXP__
CPPTEST_PRINT(cpptest_define, __FLT64_MIN_EXP__)
#endif
#ifdef __FLT64_MIN__
CPPTEST_PRINT(cpptest_define, __FLT64_MIN__)
#endif
#ifdef __FLT64_NORM_MAX__
CPPTEST_PRINT(cpptest_define, __FLT64_NORM_MAX__)
#endif
#ifdef __FLT_DECIMAL_DIG__
CPPTEST_PRINT(cpptest_define, __FLT_DECIMAL_DIG__)
#endif
#ifdef __FLT_EVAL_METHOD_TS_18661_3__
CPPTEST_PRINT(cpptest_define, __FLT_EVAL_METHOD_TS_18661_3__)
#endif
#ifdef __FLT_EVAL_METHOD__
CPPTEST_PRINT(cpptest_define, __FLT_EVAL_METHOD__)
#endif
#ifdef __FLT_IS_IEC_60559__
CPPTEST_PRINT(cpptest_define, __FLT_IS_IEC_60559__)
#endif
#ifdef __FLT_NORM_MAX__
CPPTEST_PRINT(cpptest_define, __FLT_NORM_MAX__)
#endif
#ifdef __FP_FAST_FMA
CPPTEST_PRINT(cpptest_define, __FP_FAST_FMA)
#endif
#ifdef __FP_FAST_FMAF
CPPTEST_PRINT(cpptest_define, __FP_FAST_FMAF)
#endif
#ifdef __FP_FAST_FMAF32
CPPTEST_PRINT(cpptest_define, __FP_FAST_FMAF32)
#endif
#ifdef __FP_FAST_FMAF32x
CPPTEST_PRINT(cpptest_define, __FP_FAST_FMAF32x)
#endif
#ifdef __FP_FAST_FMAF64
CPPTEST_PRINT(cpptest_define, __FP_FAST_FMAF64)
#endif
#ifdef __FXSR__
CPPTEST_PRINT(cpptest_define, __FXSR__)
#endif
#ifdef __GCC_CONSTRUCTIVE_SIZE
CPPTEST_PRINT(cpptest_define, __GCC_CONSTRUCTIVE_SIZE)
#endif
#ifdef __GCC_DESTRUCTIVE_SIZE
CPPTEST_PRINT(cpptest_define, __GCC_DESTRUCTIVE_SIZE)
#endif
#ifdef __GCC_HAVE_SYNC_COMPARE_AND_SWAP_1
CPPTEST_PRINT(cpptest_define, __GCC_HAVE_SYNC_COMPARE_AND_SWAP_1)
#endif
#ifdef __GCC_HAVE_SYNC_COMPARE_AND_SWAP_2
CPPTEST_PRINT(cpptest_define, __GCC_HAVE_SYNC_COMPARE_AND_SWAP_2)
#endif
#ifdef __GCC_HAVE_SYNC_COMPARE_AND_SWAP_4
CPPTEST_PRINT(cpptest_define, __GCC_HAVE_SYNC_COMPARE_AND_SWAP_4)
#endif
#ifdef __GCC_HAVE_SYNC_COMPARE_AND_SWAP_8
CPPTEST_PRINT(cpptest_define, __GCC_HAVE_SYNC_COMPARE_AND_SWAP_8)
#endif
#ifdef __GCC_IEC_559
CPPTEST_PRINT(cpptest_define, __GCC_IEC_559)
#endif
#ifdef __GCC_IEC_559_COMPLEX
CPPTEST_PRINT(cpptest_define, __GCC_IEC_559_COMPLEX)
#endif
#ifdef __GLIBCXX_BITSIZE_INT_N_0
CPPTEST_PRINT(cpptest_define, __GLIBCXX_BITSIZE_INT_N_0)
#endif
#ifdef __GLIBCXX_TYPE_INT_N_0
CPPTEST_PRINT(cpptest_define, __GLIBCXX_TYPE_INT_N_0)
#endif
#ifdef __GNUC_EXECUTION_CHARSET_NAME
CPPTEST_PRINT(cpptest_define, __GNUC_EXECUTION_CHARSET_NAME)
#endif
#ifdef __GNUC_WIDE_EXECUTION_CHARSET_NAME
CPPTEST_PRINT(cpptest_define, __GNUC_WIDE_EXECUTION_CHARSET_NAME)
#endif
#ifdef __GXX_EXPERIMENTAL_CXX0X__
CPPTEST_PRINT(cpptest_define, __GXX_EXPERIMENTAL_CXX0X__)
#endif
#ifdef __HAVE_BSWAP__
CPPTEST_PRINT(cpptest_define, __HAVE_BSWAP__)
#endif
#ifdef __HAVE_SPECULATION_SAFE_VALUE
CPPTEST_PRINT(cpptest_define, __HAVE_SPECULATION_SAFE_VALUE)
#endif
#ifdef __INT16_MAX__
CPPTEST_PRINT(cpptest_define, __INT16_MAX__)
#endif
#ifdef __INT32_MAX__
CPPTEST_PRINT(cpptest_define, __INT32_MAX__)
#endif
#ifdef __INT64_MAX__
CPPTEST_PRINT(cpptest_define, __INT64_MAX__)
#endif
#ifdef __INT8_MAX__
CPPTEST_PRINT(cpptest_define, __INT8_MAX__)
#endif
#ifdef __INTPTR_MAX__
CPPTEST_PRINT(cpptest_define, __INTPTR_MAX__)
#endif
#ifdef __INT_FAST16_MAX__
CPPTEST_PRINT(cpptest_define, __INT_FAST16_MAX__)
#endif
#ifdef __INT_FAST16_TYPE__
CPPTEST_PRINT(cpptest_define, __INT_FAST16_TYPE__)
#endif
#ifdef __INT_FAST32_MAX__
CPPTEST_PRINT(cpptest_define, __INT_FAST32_MAX__)
#endif
#ifdef __INT_FAST32_TYPE__
CPPTEST_PRINT(cpptest_define, __INT_FAST32_TYPE__)
#endif
#ifdef __INT_FAST64_MAX__
CPPTEST_PRINT(cpptest_define, __INT_FAST64_MAX__)
#endif
#ifdef __INT_FAST64_TYPE__
CPPTEST_PRINT(cpptest_define, __INT_FAST64_TYPE__)
#endif
#ifdef __INT_FAST8_MAX__
CPPTEST_PRINT(cpptest_define, __INT_FAST8_MAX__)
#endif
#ifdef __INT_FAST8_TYPE__
CPPTEST_PRINT(cpptest_define, __INT_FAST8_TYPE__)
#endif
#ifdef __INT_LEAST16_MAX__
CPPTEST_PRINT(cpptest_define, __INT_LEAST16_MAX__)
#endif
#ifdef __INT_LEAST16_TYPE__
CPPTEST_PRINT(cpptest_define, __INT_LEAST16_TYPE__)
#endif
#ifdef __INT_LEAST32_MAX__
CPPTEST_PRINT(cpptest_define, __INT_LEAST32_MAX__)
#endif
#ifdef __INT_LEAST32_TYPE__
CPPTEST_PRINT(cpptest_define, __INT_LEAST32_TYPE__)
#endif
#ifdef __INT_LEAST64_MAX__
CPPTEST_PRINT(cpptest_define, __INT_LEAST64_MAX__)
#endif
#ifdef __INT_LEAST64_TYPE__
CPPTEST_PRINT(cpptest_define, __INT_LEAST64_TYPE__)
#endif
#ifdef __INT_LEAST8_MAX__
CPPTEST_PRINT(cpptest_define, __INT_LEAST8_MAX__)
#endif
#ifdef __INT_LEAST8_TYPE__
CPPTEST_PRINT(cpptest_define, __INT_LEAST8_TYPE__)
#endif
#ifdef __LDBL_DECIMAL_DIG__
CPPTEST_PRINT(cpptest_define, __LDBL_DECIMAL_DIG__)
#endif
#ifdef __LDBL_IS_IEC_60559__
CPPTEST_PRINT(cpptest_define, __LDBL_IS_IEC_60559__)
#endif
#ifdef __LDBL_NORM_MAX__
CPPTEST_PRINT(cpptest_define, __LDBL_NORM_MAX__)
#endif
#ifdef __LONGDOUBLE128
CPPTEST_PRINT(cpptest_define, __LONGDOUBLE128)
#endif
#ifdef __LONG_DOUBLE_128__
CPPTEST_PRINT(cpptest_define, __LONG_DOUBLE_128__)
#endif
#ifdef __LONG_DOUBLE_IBM128__
CPPTEST_PRINT(cpptest_define, __LONG_DOUBLE_IBM128__)
#endif
#ifdef __LONG_LONG_WIDTH__
CPPTEST_PRINT(cpptest_define, __LONG_LONG_WIDTH__)
#endif
#ifdef __MMX_WITH_SSE__
CPPTEST_PRINT(cpptest_define, __MMX_WITH_SSE__)
#endif
#ifdef __MMX__
CPPTEST_PRINT(cpptest_define, __MMX__)
#endif
#ifdef __PPC
CPPTEST_PRINT(cpptest_define, __PPC)
#endif
#ifdef __PPC__
CPPTEST_PRINT(cpptest_define, __PPC__)
#endif
#ifdef __PTRDIFF_MAX__
CPPTEST_PRINT(cpptest_define, __PTRDIFF_MAX__)
#endif
#ifdef __REGISTER_PREFIX__
CPPTEST_PRINT(cpptest_define, __REGISTER_PREFIX__)
#endif
#ifdef __SCHAR_MAX__
CPPTEST_PRINT(cpptest_define, __SCHAR_MAX__)
#endif
#ifdef __SCHAR_WIDTH__
CPPTEST_PRINT(cpptest_define, __SCHAR_WIDTH__)
#endif
#ifdef __SEG_FS
CPPTEST_PRINT(cpptest_define, __SEG_FS)
#endif
#ifdef __SEG_GS
CPPTEST_PRINT(cpptest_define, __SEG_GS)
#endif
#ifdef __SHRT_MAX__
CPPTEST_PRINT(cpptest_define, __SHRT_MAX__)
#endif
#ifdef __SHRT_WIDTH__
CPPTEST_PRINT(cpptest_define, __SHRT_WIDTH__)
#endif
#ifdef __SIG_ATOMIC_MAX__
CPPTEST_PRINT(cpptest_define, __SIG_ATOMIC_MAX__)
#endif
#ifdef __SIG_ATOMIC_MIN__
CPPTEST_PRINT(cpptest_define, __SIG_ATOMIC_MIN__)
#endif
#ifdef __SIG_ATOMIC_TYPE__
CPPTEST_PRINT(cpptest_define, __SIG_ATOMIC_TYPE__)
#endif
#ifdef __SIZEOF_FLOAT128__
CPPTEST_PRINT(cpptest_define, __SIZEOF_FLOAT128__)
#endif
#ifdef __SIZEOF_FLOAT80__
CPPTEST_PRINT(cpptest_define, __SIZEOF_FLOAT80__)
#endif
#ifdef __SIZEOF_INT128__
CPPTEST_PRINT(cpptest_define, __SIZEOF_INT128__)
#endif
#ifdef __SSE2_MATH__
CPPTEST_PRINT(cpptest_define, __SSE2_MATH__)
#endif
#ifdef __SSE2__
CPPTEST_PRINT(cpptest_define, __SSE2__)
#endif
#ifdef __SSE_MATH__
CPPTEST_PRINT(cpptest_define, __SSE_MATH__)
#endif
#ifdef __SSE__
CPPTEST_PRINT(cpptest_define, __SSE__)
#endif
#ifdef __SSP_STRONG__
CPPTEST_PRINT(cpptest_define, __SSP_STRONG__)
#endif
#ifdef __STDCPP_DEFAULT_NEW_ALIGNMENT__
CPPTEST_PRINT(cpptest_define, __STDCPP_DEFAULT_NEW_ALIGNMENT__)
#endif
#ifdef __STDC_IEC_559_COMPLEX__
CPPTEST_PRINT(cpptest_define, __STDC_IEC_559_COMPLEX__)
#endif
#ifdef __STDC_IEC_559__
CPPTEST_PRINT(cpptest_define, __STDC_IEC_559__)
#endif
#ifdef __STDC_IEC_60559_BFP__
CPPTEST_PRINT(cpptest_define, __STDC_IEC_60559_BFP__)
#endif
#ifdef __STDC_IEC_60559_COMPLEX__
CPPTEST_PRINT(cpptest_define, __STDC_IEC_60559_COMPLEX__)
#endif
#ifdef __STDC_ISO_10646__
CPPTEST_PRINT(cpptest_define, __STDC_ISO_10646__)
#endif
#ifdef __STDC_UTF_16__
CPPTEST_PRINT(cpptest_define, __STDC_UTF_16__)
#endif
#ifdef __STDC_UTF_32__
CPPTEST_PRINT(cpptest_define, __STDC_UTF_32__)
#endif
#ifdef __UINT16_MAX__
CPPTEST_PRINT(cpptest_define, __UINT16_MAX__)
#endif
#ifdef __UINT16_TYPE__
CPPTEST_PRINT(cpptest_define, __UINT16_TYPE__)
#endif
#ifdef __UINT32_MAX__
CPPTEST_PRINT(cpptest_define, __UINT32_MAX__)
#endif
#ifdef __UINT32_TYPE__
CPPTEST_PRINT(cpptest_define, __UINT32_TYPE__)
#endif
#ifdef __UINT64_MAX__
CPPTEST_PRINT(cpptest_define, __UINT64_MAX__)
#endif
#ifdef __UINT64_TYPE__
CPPTEST_PRINT(cpptest_define, __UINT64_TYPE__)
#endif
#ifdef __UINT8_MAX__
CPPTEST_PRINT(cpptest_define, __UINT8_MAX__)
#endif
#ifdef __UINT8_TYPE__
CPPTEST_PRINT(cpptest_define, __UINT8_TYPE__)
#endif
#ifdef __UINTMAX_MAX__
CPPTEST_PRINT(cpptest_define, __UINTMAX_MAX__)
#endif
#ifdef __UINTPTR_MAX__
CPPTEST_PRINT(cpptest_define, __UINTPTR_MAX__)
#endif
#ifdef __UINTPTR_TYPE__
CPPTEST_PRINT(cpptest_define, __UINTPTR_TYPE__)
#endif
#ifdef __UINT_FAST16_MAX__
CPPTEST_PRINT(cpptest_define, __UINT_FAST16_MAX__)
#endif
#ifdef __UINT_FAST16_TYPE__
CPPTEST_PRINT(cpptest_define, __UINT_FAST16_TYPE__)
#endif
#ifdef __UINT_FAST32_MAX__
CPPTEST_PRINT(cpptest_define, __UINT_FAST32_MAX__)
#endif
#ifdef __UINT_FAST32_TYPE__
CPPTEST_PRINT(cpptest_define, __UINT_FAST32_TYPE__)
#endif
#ifdef __UINT_FAST64_MAX__
CPPTEST_PRINT(cpptest_define, __UINT_FAST64_MAX__)
#endif
#ifdef __UINT_FAST64_TYPE__
CPPTEST_PRINT(cpptest_define, __UINT_FAST64_TYPE__)
#endif
#ifdef __UINT_FAST8_MAX__
CPPTEST_PRINT(cpptest_define, __UINT_FAST8_MAX__)
#endif
#ifdef __UINT_FAST8_TYPE__
CPPTEST_PRINT(cpptest_define, __UINT_FAST8_TYPE__)
#endif
#ifdef __UINT_LEAST16_MAX__
CPPTEST_PRINT(cpptest_define, __UINT_LEAST16_MAX__)
#endif
#ifdef __UINT_LEAST16_TYPE__
CPPTEST_PRINT(cpptest_define, __UINT_LEAST16_TYPE__)
#endif
#ifdef __UINT_LEAST32_MAX__
CPPTEST_PRINT(cpptest_define, __UINT_LEAST32_MAX__)
#endif
#ifdef __UINT_LEAST32_TYPE__
CPPTEST_PRINT(cpptest_define, __UINT_LEAST32_TYPE__)
#endif
#ifdef __UINT_LEAST64_MAX__
CPPTEST_PRINT(cpptest_define, __UINT_LEAST64_MAX__)
#endif
#ifdef __UINT_LEAST64_TYPE__
CPPTEST_PRINT(cpptest_define, __UINT_LEAST64_TYPE__)
#endif
#ifdef __UINT_LEAST8_MAX__
CPPTEST_PRINT(cpptest_define, __UINT_LEAST8_MAX__)
#endif
#ifdef __UINT_LEAST8_TYPE__
CPPTEST_PRINT(cpptest_define, __UINT_LEAST8_TYPE__)
#endif
#ifdef __VEC_ELEMENT_REG_ORDER__
CPPTEST_PRINT(cpptest_define, __VEC_ELEMENT_REG_ORDER__)
#endif
#ifdef __WCHAR_MIN__
CPPTEST_PRINT(cpptest_define, __WCHAR_MIN__)
#endif
#ifdef __WINT_MIN__
CPPTEST_PRINT(cpptest_define, __WINT_MIN__)
#endif
#ifdef __amd64
CPPTEST_PRINT(cpptest_define, __amd64)
#endif
#ifdef __amd64__
CPPTEST_PRINT(cpptest_define, __amd64__)
#endif
#ifdef __builtin_vsx_vperm
CPPTEST_PRINT(cpptest_define, __builtin_vsx_vperm)
#endif
#ifdef __builtin_vsx_xvmaddadp
CPPTEST_PRINT(cpptest_define, __builtin_vsx_xvmaddadp)
#endif
#ifdef __builtin_vsx_xvmaddasp
CPPTEST_PRINT(cpptest_define, __builtin_vsx_xvmaddasp)
#endif
#ifdef __builtin_vsx_xvmaddmdp
CPPTEST_PRINT(cpptest_define, __builtin_vsx_xvmaddmdp)
#endif
#ifdef __builtin_vsx_xvmaddmsp
CPPTEST_PRINT(cpptest_define, __builtin_vsx_xvmaddmsp)
#endif
#ifdef __builtin_vsx_xvmsubadp
CPPTEST_PRINT(cpptest_define, __builtin_vsx_xvmsubadp)
#endif
#ifdef __builtin_vsx_xvmsubasp
CPPTEST_PRINT(cpptest_define, __builtin_vsx_xvmsubasp)
#endif
#ifdef __builtin_vsx_xvmsubmdp
CPPTEST_PRINT(cpptest_define, __builtin_vsx_xvmsubmdp)
#endif
#ifdef __builtin_vsx_xvmsubmsp
CPPTEST_PRINT(cpptest_define, __builtin_vsx_xvmsubmsp)
#endif
#ifdef __builtin_vsx_xvnmaddadp
CPPTEST_PRINT(cpptest_define, __builtin_vsx_xvnmaddadp)
#endif
#ifdef __builtin_vsx_xvnmaddasp
CPPTEST_PRINT(cpptest_define, __builtin_vsx_xvnmaddasp)
#endif
#ifdef __builtin_vsx_xvnmaddmdp
CPPTEST_PRINT(cpptest_define, __builtin_vsx_xvnmaddmdp)
#endif
#ifdef __builtin_vsx_xvnmaddmsp
CPPTEST_PRINT(cpptest_define, __builtin_vsx_xvnmaddmsp)
#endif
#ifdef __builtin_vsx_xvnmsubadp
CPPTEST_PRINT(cpptest_define, __builtin_vsx_xvnmsubadp)
#endif
#ifdef __builtin_vsx_xvnmsubasp
CPPTEST_PRINT(cpptest_define, __builtin_vsx_xvnmsubasp)
#endif
#ifdef __builtin_vsx_xvnmsubmdp
CPPTEST_PRINT(cpptest_define, __builtin_vsx_xvnmsubmdp)
#endif
#ifdef __builtin_vsx_xvnmsubmsp
CPPTEST_PRINT(cpptest_define, __builtin_vsx_xvnmsubmsp)
#endif
#ifdef __builtin_vsx_xxland
CPPTEST_PRINT(cpptest_define, __builtin_vsx_xxland)
#endif
#ifdef __builtin_vsx_xxlandc
CPPTEST_PRINT(cpptest_define, __builtin_vsx_xxlandc)
#endif
#ifdef __builtin_vsx_xxlnor
CPPTEST_PRINT(cpptest_define, __builtin_vsx_xxlnor)
#endif
#ifdef __builtin_vsx_xxlor
CPPTEST_PRINT(cpptest_define, __builtin_vsx_xxlor)
#endif
#ifdef __builtin_vsx_xxlxor
CPPTEST_PRINT(cpptest_define, __builtin_vsx_xxlxor)
#endif
#ifdef __builtin_vsx_xxsel
CPPTEST_PRINT(cpptest_define, __builtin_vsx_xxsel)
#endif
#ifdef __cpp_aggregate_bases
CPPTEST_PRINT(cpptest_define, __cpp_aggregate_bases)
#endif
#ifdef __cpp_aggregate_nsdmi
CPPTEST_PRINT(cpptest_define, __cpp_aggregate_nsdmi)
#endif
#ifdef __cpp_alias_templates
CPPTEST_PRINT(cpptest_define, __cpp_alias_templates)
#endif
#ifdef __cpp_aligned_new
CPPTEST_PRINT(cpptest_define, __cpp_aligned_new)
#endif
#ifdef __cpp_capture_star_this
CPPTEST_PRINT(cpptest_define, __cpp_capture_star_this)
#endif
#ifdef __cpp_deduction_guides
CPPTEST_PRINT(cpptest_define, __cpp_deduction_guides)
#endif
#ifdef __cpp_delegating_constructors
CPPTEST_PRINT(cpptest_define, __cpp_delegating_constructors)
#endif
#ifdef __cpp_digit_separators
CPPTEST_PRINT(cpptest_define, __cpp_digit_separators)
#endif
#ifdef __cpp_enumerator_attributes
CPPTEST_PRINT(cpptest_define, __cpp_enumerator_attributes)
#endif
#ifdef __cpp_exceptions
CPPTEST_PRINT(cpptest_define, __cpp_exceptions)
#endif
#ifdef __cpp_fold_expressions
CPPTEST_PRINT(cpptest_define, __cpp_fold_expressions)
#endif
#ifdef __cpp_generic_lambdas
CPPTEST_PRINT(cpptest_define, __cpp_generic_lambdas)
#endif
#ifdef __cpp_guaranteed_copy_elision
CPPTEST_PRINT(cpptest_define, __cpp_guaranteed_copy_elision)
#endif
#ifdef __cpp_hex_float
CPPTEST_PRINT(cpptest_define, __cpp_hex_float)
#endif
#ifdef __cpp_if_constexpr
CPPTEST_PRINT(cpptest_define, __cpp_if_constexpr)
#endif
#ifdef __cpp_inheriting_constructors
CPPTEST_PRINT(cpptest_define, __cpp_inheriting_constructors)
#endif
#ifdef __cpp_init_captures
CPPTEST_PRINT(cpptest_define, __cpp_init_captures)
#endif
#ifdef __cpp_initializer_lists
CPPTEST_PRINT(cpptest_define, __cpp_initializer_lists)
#endif
#ifdef __cpp_inline_variables
CPPTEST_PRINT(cpptest_define, __cpp_inline_variables)
#endif
#ifdef __cpp_namespace_attributes
CPPTEST_PRINT(cpptest_define, __cpp_namespace_attributes)
#endif
#ifdef __cpp_nested_namespace_definitions
CPPTEST_PRINT(cpptest_define, __cpp_nested_namespace_definitions)
#endif
#ifdef __cpp_noexcept_function_type
CPPTEST_PRINT(cpptest_define, __cpp_noexcept_function_type)
#endif
#ifdef __cpp_nontype_template_args
CPPTEST_PRINT(cpptest_define, __cpp_nontype_template_args)
#endif
#ifdef __cpp_nontype_template_parameter_auto
CPPTEST_PRINT(cpptest_define, __cpp_nontype_template_parameter_auto)
#endif
#ifdef __cpp_nsdmi
CPPTEST_PRINT(cpptest_define, __cpp_nsdmi)
#endif
#ifdef __cpp_range_based_for
CPPTEST_PRINT(cpptest_define, __cpp_range_based_for)
#endif
#ifdef __cpp_ref_qualifiers
CPPTEST_PRINT(cpptest_define, __cpp_ref_qualifiers)
#endif
#ifdef __cpp_return_type_deduction
CPPTEST_PRINT(cpptest_define, __cpp_return_type_deduction)
#endif
#ifdef __cpp_rtti
CPPTEST_PRINT(cpptest_define, __cpp_rtti)
#endif
#ifdef __cpp_runtime_arrays
CPPTEST_PRINT(cpptest_define, __cpp_runtime_arrays)
#endif
#ifdef __cpp_rvalue_reference
CPPTEST_PRINT(cpptest_define, __cpp_rvalue_reference)
#endif
#ifdef __cpp_sized_deallocation
CPPTEST_PRINT(cpptest_define, __cpp_sized_deallocation)
#endif
#ifdef __cpp_structured_bindings
CPPTEST_PRINT(cpptest_define, __cpp_structured_bindings)
#endif
#ifdef __cpp_template_auto
CPPTEST_PRINT(cpptest_define, __cpp_template_auto)
#endif
#ifdef __cpp_template_template_args
CPPTEST_PRINT(cpptest_define, __cpp_template_template_args)
#endif
#ifdef __cpp_threadsafe_static_init
CPPTEST_PRINT(cpptest_define, __cpp_threadsafe_static_init)
#endif
#ifdef __cpp_variable_templates
CPPTEST_PRINT(cpptest_define, __cpp_variable_templates)
#endif
#ifdef __cpp_variadic_using
CPPTEST_PRINT(cpptest_define, __cpp_variadic_using)
#endif
#ifdef __k8
CPPTEST_PRINT(cpptest_define, __k8)
#endif
#ifdef __k8__
CPPTEST_PRINT(cpptest_define, __k8__)
#endif
#ifdef __pixel
CPPTEST_PRINT(cpptest_define, __pixel)
#endif
#ifdef __powerpc
CPPTEST_PRINT(cpptest_define, __powerpc)
#endif
#ifdef __powerpc__
CPPTEST_PRINT(cpptest_define, __powerpc__)
#endif
#ifdef __vector
CPPTEST_PRINT(cpptest_define, __vector)
#endif
#ifdef __x86_64
CPPTEST_PRINT(cpptest_define, __x86_64)
#endif
#ifdef __x86_64__
CPPTEST_PRINT(cpptest_define, __x86_64__)
#endif
#ifdef powerpc
CPPTEST_PRINT(cpptest_define, powerpc)
#endif
#ifdef __AMX_SUPPORTED__
CPPTEST_PRINT(cpptest_define, __AMX_SUPPORTED__)
#endif
#ifdef __CLANG_CUDA_APPROX_TRANSCENDENTALS__
CPPTEST_PRINT(cpptest_define, __CLANG_CUDA_APPROX_TRANSCENDENTALS__)
#endif
#ifdef __FAST_MATH__
CPPTEST_PRINT(cpptest_define, __FAST_MATH__)
#endif
#ifdef __INTEL_CLANG_COMPILER
CPPTEST_PRINT(cpptest_define, __INTEL_CLANG_COMPILER)
#endif
#ifdef __INTEL_LLVM_COMPILER
CPPTEST_PRINT(cpptest_define, __INTEL_LLVM_COMPILER)
#endif
#ifdef __I__
CPPTEST_PRINT(cpptest_define, __I__)
#endif
#ifdef __clang_literal_encoding__
CPPTEST_PRINT(cpptest_define, __clang_literal_encoding__)
#endif
#ifdef __clang_wide_literal_encoding__
CPPTEST_PRINT(cpptest_define, __clang_wide_literal_encoding__)
#endif
#ifdef __seg_fs
CPPTEST_PRINT(cpptest_define, __seg_fs)
#endif
#ifdef __seg_gs
CPPTEST_PRINT(cpptest_define, __seg_gs)
#endif
#ifdef __has_feature
#endif
#ifdef __has_extension
#endif
#ifdef __has_builtin
#endif
#ifdef __has_cpp_attribute
#endif
#ifdef __has_c_attribute
#endif
#ifdef __has_attribute
#endif
#ifdef __has_declspec_attribute
#endif
#ifdef __is_identifier
#endif
