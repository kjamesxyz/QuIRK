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

def grow_tree() -> ET.Element:
    '''Constructs the Element Tree'''
    root = ET.Element("ParameterList")

    linear_solver = add_parameter_list(root, "Linear Solver")
    add_parameter(linear_solver, name="Max Iterations", type="int", value=500)
    add_parameter(linear_solver, name="Method", type="string", value="GMRES")

    preconditioner = add_parameter_list(linear_solver, "Preconditioner")
    add_parameter(preconditioner, name="Type", type="string", value="ML")
    add_parameter(preconditioner, name="Problem Type", type="string", value="SA")

    ml_settings = add_parameter_list(preconditioner, "ML Settings")
    add_parameter(ml_settings, name="Output", type="int", value="10")

    add_parameter(linear_solver, name="Tolerance", type="double", value=1e-12)
    add_parameter(linear_solver, name="Type", type="string", value="Aztec")
    add_parameter(linear_solver, name="Verbosity", type="int", value=0)

    return root 

def write(root: ET.Element, path: str) -> None:
    '''Writes out Element tree <root> to path <path>'''
    ET.indent(root, space="  ")
    tree = ET.ElementTree(root)
    tree.write(path, encoding="unicode", xml_declaration=False)

def main():
    root = grow_tree()
    output_path = "py-aztec-ml.xml"
    write(root,output_path)
    print(f"Wrote to {output_path}")

if __name__ == "__main__":
    main()
