#include "SVGElements.hpp"
#include <vector>
#include <sstream>
using namespace std;
namespace svg
{
    // These must be defined!
    SVGElement::SVGElement(const vector<string> &id, const vector<string> &transform, const Point &transform_origin) {
        this->id = id;
        this->transform = transform;
        this->transform_origin = transform_origin;
    }
    SVGElement::~SVGElement() {}

    vector<string> SVGElement::get_id() const {return id;}
    vector<string> SVGElement::get_transform() const {return transform;}
    Point SVGElement::get_transform_origin() const {return transform_origin;}
    void SVGElement::update(const vector<string> &x, const vector<string> &y, const Point &z) {
        id = x;
        for (auto it = y.rbegin(); it != y.rend(); ++it) {
            transform.insert(transform.begin(), *it);
        }
        if ((z.x != 0) | (z.y != 0)) transform_origin = z;
    }

    // Ellipse (initial code provided)
    Ellipse::Ellipse(const Color &fill,
                     const Point &center,
                     const Point &radius, 
                     const vector<string> &id, 
                     const vector<string> &transform, 
                     const Point &transform_origin)
        : SVGElement(id, transform, transform_origin), fill(fill), center(center), radius(radius)
    {
    }
    void Ellipse::draw(PNGImage &img) const
    {
        Point tempc = center;
        Point tempr = radius;
        for (string i : get_transform()) {

            size_t pos=0;
                while(pos < i.length()) {
                    if (i[pos] == '(') break;
                    pos++;
                }
                string nums = i.substr(pos+1,i.length()-2-pos);

            if (i[0] == 'r') tempc = tempc.rotate(get_transform_origin(), stoi(nums)); 
            else if (i[0] == 's') tempc = tempc.scale(get_transform_origin(), stoi(nums)), tempr.x *= stoi(nums), tempr.y *= stoi(nums);
            else if (i[0] == 't') {
                string x = "", y = "", word = "";
                    for (auto j : nums) {
                        if ((isdigit(j)) | (j == '-')) word += j;
                        else if (isdigit(j) == false && x == "") x = word, word = "";
                    }
                    y = word;
                tempc = tempc.translate({stoi(x), stoi(y)});
            }
        }
        img.draw_ellipse(tempc, tempr, fill);
    }

    SVGElement* Ellipse::copy() const {
        return new Ellipse(fill, center, radius, get_id(), get_transform(), get_transform_origin());
    }
    // @todo provide the implementation of SVGElement derived classes
    // HERE -->


    // Implementação das funções do circle
    Circle::Circle(const Color &fill,
                     const Point &center,
                     const Point &radius,
                     const vector<string> &id, 
                     const vector<string> &transform, 
                     const Point &transform_origin)
        : Ellipse(fill, center, radius, id, transform, transform_origin)
    {
    }
    // visto que rx = ry, pode se usar a mesma função que a ellipse que se encontra disponibilizada no PNGImage
    void Circle::draw(PNGImage &img) const  
    {
        Point tempc = get_center();
        Point tempr = get_radius();
        for (string i : get_transform()) {

            size_t pos=0;
                while(pos < i.length()) {
                    if (i[pos] == '(') break;
                    pos++;
                }
                string nums = i.substr(pos+1,i.length()-2-pos);

            if (i[0] == 'r') tempc = tempc.rotate(get_transform_origin(), stoi(nums)); 
            else if (i[0] == 's') tempc = tempc.scale(get_transform_origin(), stoi(nums)), tempr.x *= stoi(nums), tempr.y *= stoi(nums);
            else if (i[0] == 't') {
                string x = "", y = "", word = "";
                    for (auto j : nums) {
                        if ((isdigit(j)) | (j == '-')) word += j;
                        else if (isdigit(j) == false && x == "") x = word, word = "";
                    }
                    y = word;
                tempc = tempc.translate({stoi(x), stoi(y)});
            }
        }
        img.draw_ellipse(tempc, tempr, get_fill());
    }

    SVGElement* Circle::copy() const {
        return new Circle(get_fill(), get_center(), get_radius(), get_id(), get_transform(), get_transform_origin());
    }


    // Implementação das funções da polyline
    Polyline::Polyline(const Color &stroke,
                     const std::string &points,
                     const vector<string> &id, 
                     const vector<string> &transform, 
                     const Point &transform_origin)
        : SVGElement(id, transform, transform_origin), stroke(stroke), points(points)
    {
    }
    void Polyline::draw(PNGImage &img) const
    {   
        // Transformar a string de valores num vetor de Points 
        // Criar um novo objeto istringstream para ler da string 'points'
        istringstream iss(points);
            // String temporária para armazenar cada par de coordenadas
            string n;
            // Vetor para armazenar os objetos Point
            vector<Point> pointss;

            // Iterar sobre os valores da string separados por espaços
            while (iss >> n) {
                // Strings temporárias para armazenar os valores x e y
                string a = "", b = "";
                size_t start = 0, end = 0;
                // Encontrar os valores separados por vírgulas
                while( (start=n.find_first_not_of(',',end)) != string::npos ) {
                    // Encontrar a posição da próxima vírgula
                    end = n.find_first_of(',', start);
                    // Guardar numa nova variável a substring entre 'start' e 'end'
                    string word = n.substr(start, end - start);
                    // Se 'a' ainda não foi atribuído, atribuir 'word' a 'a'
                    if ( a == "" ) {
                        a = word;
                    }
                    // Caso contrário, atribuir 'word' a 'b'
                    else {
                        b = word;
                    }
                }
                // converter as strings a e b para inteiros
                // criar um Point com os valores de a e b
                // colocá-lo dentro do vetor svg_element
                pointss.push_back(Point({stoi(a), stoi(b)}));
            }
        Point temp;  // Usado para guardar um dos pontos para usar a função draw_line
        int l = 0;  // Usado para saber que o for loop já foi executado 1x
        // Na primeira iteração o valor temp guarda o valor de i
        for (Point k: pointss) {  

            for (string i : get_transform()) {
                size_t pos=0;
                while(pos < i.length()) {
                    if (i[pos] == '(') break;
                    pos++;
                }
                string nums = i.substr(pos+1,i.length()-2-pos);

                if (i[0] == 'r') k = k.rotate(get_transform_origin(), stoi(nums)); 
                else if (i[0] == 's') k = k.scale(get_transform_origin(), stoi(nums));
                else if (i[0] == 't') {
                    string x = "", y = "", word = "";
                    for (auto j : nums) {
                        if ((isdigit(j)) | (j == '-')) word += j;
                        else if (isdigit(j) == false && x == "") x = word, word = "";
                    }
                    y = word;
                    k = k.translate({stoi(x), stoi(y)});
                }
            }

            if (l == 0) {          // Nas próximas iterações desenha a linha de temp a i sucessivamente
                temp = k;
                l += 1;
                continue;
            }
             // Nas próximas iterações, desenha a linha de temp para i sucessivamente
            img.draw_line(temp, k, stroke);
            // Atualiza temp para o ponto atual
            temp = k;
        }
    }

    SVGElement* Polyline::copy() const {
        return new Polyline(stroke, points, get_id(), get_transform(), get_transform_origin());
    }


    // Implementação das funções da line
    Line::Line(const Color &stroke,
                    const string points,
                    const vector<string> &id, 
                    const vector<string> &transform, 
                    const Point &transform_origin)
        : Polyline(stroke, points, id, transform, transform_origin)
    {
    }
    void Line::draw(PNGImage &img) const  
    {
        istringstream iss(get_points());
            string n;
            vector<Point> pointss;

            while (iss >> n) {
                string a = "", b = "";
                size_t start = 0, end = 0;
                while( (start=n.find_first_not_of(',',end)) != string::npos ) {
                    end = n.find_first_of(',', start);
                    string word = n.substr(start, end - start);
                    if ( a == "" ) {
                        a = word;
                    }
                    else {
                        b = word;
                    }
                }
                pointss.push_back(Point({stoi(a), stoi(b)}));
            }
        Point temp;  // Usado para guardar um dos pontos para usar a função draw_line
        int l = 0;  // Usado para saber que o for loop já foi executado 1x
        // Na primeira iteração o valor temp guarda o valor de i
        for (Point k: pointss) {  

            for (string i : get_transform()) {
                size_t pos=0;
                while(pos < i.length()) {
                    if (i[pos] == '(') break;
                    pos++;
                }
                string nums = i.substr(pos+1,i.length()-2-pos);

                if (i[0] == 'r') k = k.rotate(get_transform_origin(), stoi(nums)); 
                else if (i[0] == 's') k = k.scale(get_transform_origin(), stoi(nums));
                else if (i[0] == 't') {
                    string x = "", y = "", word = "";
                    for (auto j : nums) {
                        if ((isdigit(j)) | (j == '-')) word += j;
                        else if (isdigit(j) == false && x == "") x = word, word = "";
                    }
                    y = word;
                    k = k.translate({stoi(x), stoi(y)});
                }
            }

            if (l == 0) {          // Nas próximas iterações desenha a linha de temp a i sucessivamente
                temp = k;
                l += 1;
                continue;
            }
             // Nas próximas iterações, desenha a linha de temp para i sucessivamente
            img.draw_line(temp, k, get_stroke());
            // Atualiza temp para o ponto atual
            temp = k;
        }
    }

    SVGElement* Line::copy() const {
        return new Line(get_stroke(), get_points(), get_id(), get_transform(), get_transform_origin());
    }

    // Implementação das funções da polygon
    Polygon::Polygon(const Color &fill,
                     const std::string &points1,
                     const vector<string> &id, 
                     const vector<string> &transform, 
                     const Point &transform_origin)
        : SVGElement(id, transform, transform_origin), fill(fill), points1(points1)
    {
    }
    void Polygon::draw(PNGImage &img) const
    {
        // Transformar a string de valores num vetor de Points, através do mesmo raciocínio usado para Polyline
        istringstream iss(points1);
            string n;
            vector<Point> pointss;
            while (iss >> n) {
                string a = "", b = "";
                size_t start = 0, end = 0;
                while( (start=n.find_first_not_of(',',end)) != string::npos ) {
                    end = n.find_first_of(',', start);
                    string word = n.substr(start, end - start);
                    if ( a == "" ) {
                        a = word;
                    }
                    else {
                        b = word;
                    }
                }
                Point temp = Point({stoi(a), stoi(b)});

                for (string i : get_transform()) {
                size_t pos=0;
                while(pos < i.length()) {
                    if (i[pos] == '(') break;
                    pos++;
                }
                string nums = i.substr(pos+1,i.length()-2-pos);

                if (i[0] == 'r') temp = temp.rotate(get_transform_origin(), stoi(nums)); 
                else if (i[0] == 's') temp = temp.scale(get_transform_origin(), stoi(nums));
                else if (i[0] == 't') {
                    string x = "", y = "", word = "";
                    for (auto j : nums) {
                        if ((isdigit(j)) | (j == '-')) word += j;
                        else if (isdigit(j) == false && x == "") x = word, word = "";
                    }
                    y = word;
                    temp = temp.translate({stoi(x), stoi(y)});
                }
            }
                pointss.push_back(temp);
            }

        
        img.draw_polygon(pointss, fill); // função disponibilizada no PNGImage
    }

    SVGElement* Polygon::copy() const {
        return new Polygon(fill, points1, get_id(), get_transform(), get_transform_origin());
    }

    // Implementação das funções da Rectangle
    Rectangle::Rectangle(const Color &fill,
                         const string &points1,
                         const vector<string> &id, 
                         const vector<string> &transform, 
                         const Point &transform_origin)
        : Polygon(fill, points1, id, transform, transform_origin)
    {
    }
    void Rectangle::draw(PNGImage &img) const
    {
        istringstream iss(get_points1());
            string n;
            vector<Point> pointss;
            while (iss >> n) {
                string a = "", b = "";
                size_t start = 0, end = 0;
                while( (start=n.find_first_not_of(',',end)) != string::npos ) {
                    end = n.find_first_of(',', start);
                    string word = n.substr(start, end - start);
                    if ( a == "" ) {
                        a = word;
                    }
                    else {
                        b = word;
                    }
                }
                Point temp = Point({stoi(a), stoi(b)});

                for (string i : get_transform()) {
                size_t pos=0;
                while(pos < i.length()) {
                    if (i[pos] == '(') break;
                    pos++;
                }
                string nums = i.substr(pos+1,i.length()-2-pos);

                if (i[0] == 'r') temp = temp.rotate(get_transform_origin(), stoi(nums)); 
                else if (i[0] == 's') temp = temp.scale(get_transform_origin(), stoi(nums));
                else if (i[0] == 't') {
                    string x = "", y = "", word = "";
                    for (auto j : nums) {
                        if ((isdigit(j)) | (j == '-')) word += j;
                        else if (isdigit(j) == false && x == "") x = word, word = "";
                    }
                    y = word;
                    temp = temp.translate({stoi(x), stoi(y)});
                }
            }
                pointss.push_back(temp);
            }

        
        img.draw_polygon(pointss, get_fill());
    }

    SVGElement* Rectangle::copy() const {
        return new Rectangle(get_fill(), get_points1(), get_id(), get_transform(), get_transform_origin());
    }

}