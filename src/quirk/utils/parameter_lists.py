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

def export_parameter_list(plist: ET.Element, path="untitled.xml"):
        print(f'Writing parameter list to {path}')
        ET.indent(plist, space="  ")
        tree = ET.ElementTree(plist)
        tree.write(path, encoding="unicode", xml_declaration=False)
