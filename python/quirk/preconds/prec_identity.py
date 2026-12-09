# identity preconditioner
import xml.etree.ElementTree as ET 

from ..preconditioner import Preconditioner 
from ..preconditioner_registry import register_preconditioner, register_preconditioner_factory
from ..parameter_list import *

@register_preconditioner_factory("identity")
def build_IdentityPreconditioner():
    return IdentityPreconditioner()

@register_preconditioner("identity")
class IdentityPreconditioner(Preconditioner):
    def _apply(self, vec):
        return vec
    
    def _get_parameter_list(self):
        plist = ET.Element("Preconditioner")
        add_parameter(plist, name="Type", type="string", value="QuIRK")
        add_parameter(plist, name="Method", type="string", value="identity")
        return plist 

