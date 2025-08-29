#include <iostream>
#include <sstream>
#include <string>
#include "SVGElements.hpp"
#include "external/tinyxml2/tinyxml2.h"

using namespace std;
using namespace tinyxml2;

namespace svg
{

    void dump(XMLElement *elem, vector<SVGElement *>& svg_elements, vector<string> id = {}, vector<string> transform = {}, Point transform_origin = {0,0}) {
        string name_element = elem->Name();

        for (const XMLAttribute *attr = elem->FirstAttribute(); attr != nullptr; attr = attr->Next()) {
            string attr_name = attr->Name();
            if (attr_name == "id") id.push_back(elem->Attribute("id"));
            if (attr_name == "transform-origin") {
                string val = elem->Attribute("transform-origin");
                string a = "", b = "";
                size_t start = 0, end = 0;
                while( (start=val.find_first_not_of(' ',end)) != string::npos ) {
                    end = val.find_first_of(' ', start);
                    string word = val.substr(start, end - start);
                    if ( a == "" ) {
                        a = word;
                    }
                    else {
                        b = word;
                    }
                }
                transform_origin = Point({stoi(a), stoi(b)});
                
            }
            if (attr_name == "transform") {
                string temp = elem->Attribute("transform");
                bool tbool = false;
                for (auto &i : transform) {
                    if (i[0] == temp[0] && i[0] == 's') i = temp, tbool = true;
                }
                if (tbool == false) transform.insert(transform.begin(), temp);
            }
        }

        if (name_element == "ellipse") {
                SVGElement *elemento = new Ellipse(parse_color(elem->Attribute("fill")), Point({elem->IntAttribute("cx"), elem->IntAttribute("cy")}), Point({elem->IntAttribute("rx"), elem->IntAttribute("ry")}), id, transform, transform_origin);
                svg_elements.push_back(elemento);
            }
        else if (name_element == "circle") {
                SVGElement *elemento = new Circle(parse_color(elem->Attribute("fill")), Point({elem->IntAttribute("cx"), elem->IntAttribute("cy")}), Point({elem->IntAttribute("r"), elem->IntAttribute("r")}), id, transform, transform_origin);
                svg_elements.push_back(elemento);
            }
        else if (name_element == "polyline") {
                SVGElement *elemento = new Polyline(parse_color(elem->Attribute("stroke")), elem->Attribute("points"), id, transform, transform_origin);
                svg_elements.push_back(elemento);
            }
        else if (name_element == "line") {
                SVGElement *elemento = new Line(parse_color(elem->Attribute("stroke")), to_string(elem->IntAttribute("x1")) + "," + to_string(elem->IntAttribute("y1")) + " " + to_string(elem->IntAttribute("x2")) + "," + to_string(elem->IntAttribute("y2")), id, transform, transform_origin);
                svg_elements.push_back(elemento);
            }
        else if (name_element == "polygon") {
                SVGElement *elemento = new Polygon(parse_color(elem->Attribute("fill")), elem->Attribute("points"), id, transform, transform_origin);
                svg_elements.push_back(elemento);
            }
        else if (name_element == "rect") {
                SVGElement *elemento = new Rectangle(parse_color(elem->Attribute("fill")), to_string(elem->IntAttribute("x")) + "," + to_string(elem->IntAttribute("y")) + " " + to_string(elem->IntAttribute("x") + elem->IntAttribute("width") - 1) + "," + to_string(elem->IntAttribute("y")) + " " + to_string(elem->IntAttribute("x") + elem->IntAttribute("width") - 1) + "," + to_string(elem->IntAttribute("y") + elem->IntAttribute("height") - 1) + " " + to_string(elem->IntAttribute("x")) + "," + to_string(elem->IntAttribute("y") + elem->IntAttribute("height") - 1), id, transform, transform_origin);
                svg_elements.push_back(elemento);
            }
        else if (name_element == "use") {
            std::string href = elem->Attribute("href");
            href = href.substr(1); 
            std::vector<SVGElement*> new_elements;
            for (auto x : svg_elements) {
                for (auto i : x->get_id()) {
                    if (i == href) {
                    SVGElement* elemento = x->copy();
                    elemento->update(id, transform, transform_origin);
                    new_elements.push_back(elemento);
                    break;
                    }
                }
            }
            svg_elements.insert(svg_elements.end(), new_elements.begin(), new_elements.end());
        }

        
        
        for (XMLElement *child = elem->FirstChildElement(); child != nullptr; child = child->NextSiblingElement()) {
            dump(child, svg_elements, id, transform, transform_origin);
        }
    }

    void readSVG(const string& svg_file, Point& dimensions, vector<SVGElement *>& svg_elements)
    {
        XMLDocument doc;
        XMLError r = doc.LoadFile(svg_file.c_str());
        if (r != XML_SUCCESS)
        {
            throw runtime_error("Unable to load " + svg_file);
        }
        XMLElement *xml_elem = doc.RootElement();

        dimensions.x = xml_elem->IntAttribute("width");
        dimensions.y = xml_elem->IntAttribute("height");
        
        // TODO complete code -->

        dump(xml_elem, svg_elements);

    }
    
    

}