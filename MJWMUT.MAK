###############################################################################
#####               This makefile generates MJWMUT.DLL                    #####
###############################################################################
!include $(WGDEV)\src\gcrules.mak

!if $(OS) == DOS
!    if $(MODEL) == LARGE
!         error MJWMUT not supported in Large Model under DOS!
!    endif
     DLLLIB = $(DLLLIB) $(COMPILER)\lib\mathh.lib
     PRODLL = $(PRODLL) $(DOSEXT)\bc5\lib\fpdmy
!else
     PARSEOPTS = $(PARSEOPTS) -I. -DIS30
!endif

DEFILE =

DLLLIB = $(DLLLIB) wgserver.lib galgsbl.lib

!if $(OS) == WG2
DLLLIB = $(DLLLIB) $(BORLAND)\lib\mathh.lib ${DOSEXT}\bc4\lib\phapi.lib
MATHDLL = $(DOSEXT)\bc4\lib\fpdmy
DEFILE = $(WGLIBDIR)\mathdef.def
!endif

OBJFILES =          \
        $(TEMPDIR)\mjwmutde.obj  \
        $(TEMPDIR)\mjwmutut.obj  \
        $(TEMPDIR)\mjwmutsp.obj  \
        $(TEMPDIR)\mjwmutst.obj  \
        $(TEMPDIR)\mjwmutpr.obj  \
        $(TEMPDIR)\mjwmutma.obj  \
        $(TEMPDIR)\mjwmutsy.obj  \
        $(TEMPDIR)\mjwripin.obj  \
        $(TEMPDIR)\mjwmutmo.obj  \
        $(TEMPDIR)\mjwlib.obj

start:              \
     $(GCBUILD)     \
     mjwmut.dll

mjwmut.dll:         \
     $(OBJFILES)    \
     $(DLLLIB)      \
     $(DEFILE)      \
     $(VIRFILES)
     $(LINK) $(LIBCMD) @&&|
$(PRODLL) ${MATHDLL} $(OBJFILES)
$(RUNDIR)\$&
$(RUNDIR)\$&
$(DLLLIB) $(LINKDLL)
$(DEFILE)
|
