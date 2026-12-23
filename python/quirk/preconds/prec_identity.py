# identity preconditioner
import xml.etree.ElementTree as ET 

from ..preconditioner import Preconditioner 
from ..preconditioner_registry import register_preconditioner, register_preconditioner_factory
from ..parameter_list import *


@register_preconditioner_factory("Identity")
def build_IdentityPreconditioner(op, **kwargs):
    return IdentityPreconditioner(op)

@register_preconditioner("Identity")
class IdentityPreconditioner(Preconditioner):
    def __init__(self, op, **kwargs):
        super().__init__(name="Quirky Identity Preconditioner", op=op)

    def _apply(self, vec):
        return vec

# @register_preconditioner("identity")
# class IdentityPreconditioner(Preconditioner):
#     def _apply(self, vec):
#         return vec
    
#     def _get_parameter_list(self):
#         plist = ET.Element("Preconditioner")
#         add_parameter(plist, name="Type", type="string", value="QuIRK")
#         add_parameter(plist, name="Method", type="string", value="identity")
#         return plist 

