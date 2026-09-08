import xml.etree.ElementTree as ET 

def add_parameter(parent: ET.Element, name: str, type: str, value) -> ET.Element:
    '''Helper method to add a <Parameter> leaf.'''
    return ET.SubElement(
        parent, 
        "Parameter",
        {"name": name, "type": type, "value": str(value)},
    )

def add_parameter_list(parent: ET.Element, name: str) -> ET.Element:
    '''Helper method to add a <ParameterList> leaf.'''
    return ET.SubElement(
        parent, 
        "ParameterList",
        {"name": name}
    )
