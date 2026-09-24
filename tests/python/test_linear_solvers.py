import quirk 

def test_SundanceLinearSolvers_smoke():
    '''
    Smoke test for SundanceLinearSolvers
    '''
    assert hasattr(quirk.linalg, "SundanceFGMRESSolver")

    DefaultFGMRES = quirk.linalg.SundanceFGMRESSolver()
    SFGMRES = quirk.linalg.SundanceFGMRESSolver(name="QuIRKY FGMRES", maxiters=100, tol=1e-12)

    assert DefaultFGMRES is not None 
    assert SFGMRES is not None

    assert(DefaultFGMRES.name == "SundanceFGMRESSolver")
    assert(SFGMRES.name == "QuIRKY FGMRES")

    assert(DefaultFGMRES.maxiters == 500)
    assert(SFGMRES.maxiters == 100)

    assert(DefaultFGMRES.tol == 1e-8)
    assert(SFGMRES.tol == 1e-12)

def test_SundanceLinearSolver_get_parameter_list():
    '''
    Making sure that SundanceLinearSolvers can generate parameter lists
    '''
    fgmres_solver = quirk.linalg.SundanceFGMRESSolver()
    fgmres_plist = fgmres_solver.get_parameter_list()
    quirk.export_parameter_list(plist=fgmres_plist, path="../cpp/quirk-fgmres.xml")
