//! @file shape.hpp
#ifndef __svg_SVGElements_hpp__
#define __svg_SVGElements_hpp__


#include "Color.hpp"
#include "Point.hpp"
#include "PNGImage.hpp"
#include <map>

using namespace std;

namespace svg
{
    class SVGElement
    {

    public:
        SVGElement(const vector<string> &id, const vector<string> &transform, const Point &transform_origin);
        vector<string> get_id() const;
        vector<string> get_transform() const;
        Point get_transform_origin() const;
        void update(const vector<string> &x, const vector<string> &y, const Point &z);
        virtual ~SVGElement();
        virtual SVGElement* copy() const = 0;
        virtual void draw(PNGImage &img) const = 0;
    private:
        //! @param id vários id's associados a um elemento para serem usados no use
        vector<string> id;
        //! @param transform strings com os vários transforms aplicados a um elemento
        vector<string> transform;
        Point transform_origin;
    };

    // Declaration of namespace functions
    // readSVG -> implement it in readSVG.cpp
    // convert -> already given (DO NOT CHANGE) in convert.cpp

    void readSVG(const std::string &svg_file,
                 Point &dimensions,
                 std::vector<SVGElement *> &svg_elements);
    void convert(const std::string &svg_file,
                 const std::string &png_file);

    class Ellipse : public SVGElement
    {
    public:
        // Construtor para a class Ellipse
        Ellipse(const Color &fill, const Point &center, const Point &radius, const vector<string> &id, const vector<string> &transform, const Point &transform_origin);
        void draw(PNGImage &img) const override;
        Color get_fill() const {return fill;};
        Point get_center() const {return center;};
        Point get_radius() const {return radius;};
        virtual SVGElement* copy() const override;

    private:
        Color fill;
        Point center;
        Point radius;
    };
    
    // definir classe Circle
    class Circle : public Ellipse
    {
    public:
        // Construtor para a class Circle
        Circle(const Color &fill, const Point &center, const Point &radius, const vector<string> &id, const vector<string> &transform, const Point &transform_origin);
        void draw(PNGImage &img) const override;
        virtual SVGElement* copy() const override;
    };

    // definir classe Polyline
    class Polyline : public SVGElement
    {
    public:
        // Construtor para a class Polyline
        Polyline(const Color &stroke, const std::string &points, const vector<string> &id, const vector<string> &transform, const Point &transform_origin);
        void draw(PNGImage &img) const override;
        Color get_stroke() const {return stroke;};
        string get_points() const {return points;};
        virtual SVGElement* copy() const override;

    private:
        Color stroke;
        //! @param points string que contém uma sequência de coordenadas XY separadas por vírgulas
        std::string points;
    };

    // definir classe Line
    class Line : public Polyline
    {
    public:
        // Construtor para a class Line
        Line(const Color &stroke, const string points, const vector<string> &id, const vector<string> &transform, const Point &transform_origin);
        void draw(PNGImage &img) const override;
        virtual SVGElement* copy() const override;
    };

    // definir classe Polygon
    class Polygon : public SVGElement
    {
    public:
        // Construtor para a classe Polygon
        Polygon(const Color &fill, const std::string &points1, const vector<string> &id, const vector<string> &transform, const Point &transform_origin);
        void draw(PNGImage &img) const override;
        Color get_fill() const {return fill;};
        string get_points1() const {return points1;};
        virtual SVGElement* copy() const override;

    private:
        Color fill;
        //! @param points1 string que contém uma sequência de coordenadas XY separadas por vírgulas
        std::string points1;
    };

    // definir classe Rectangle
    class Rectangle : public Polygon
    {
    public:
        // Construtor para a class Rectangle
        Rectangle(const Color &fill, const string &points1, const vector<string> &id, const vector<string> &transform, const Point &transform_origin);
        void draw(PNGImage &img) const override;
        virtual SVGElement* copy() const override;
    };
}

#endif
//! @file shape.hpp
#ifndef __svg_SVGElements_hpp__
#define __svg_SVGElements_hpp__


#include "Color.hpp"
#include "Point.hpp"
#include "PNGImage.hpp"
#include <map>

using namespace std;

namespace svg
{
    class SVGElement
    {

    public:
        SVGElement(const vector<string> &id, const vector<string> &transform, const Point &transform_origin);
        vector<string> get_id() const;
        vector<string> get_transform() const;
        Point get_transform_origin() const;
        void update(const vector<string> &x, const vector<string> &y, const Point &z);
        virtual ~SVGElement();
        virtual SVGElement* copy() const = 0;
        virtual void draw(PNGImage &img) const = 0;
    private:
        //! @param id vários id's associados a um elemento para serem usados no use
        vector<string> id;
        //! @param transform strings com os vários transforms aplicados a um elemento
        vector<string> transform;
        Point transform_origin;
    };

    // Declaration of namespace functions
    // readSVG -> implement it in readSVG.cpp
    // convert -> already given (DO NOT CHANGE) in convert.cpp

    void readSVG(const std::string &svg_file,
                 Point &dimensions,
                 std::vector<SVGElement *> &svg_elements);
    void convert(const std::string &svg_file,
                 const std::string &png_file);

    class Ellipse : public SVGElement
    {
    public:
        // Construtor para a class Ellipse
        Ellipse(const Color &fill, const Point &center, const Point &radius, const vector<string> &id, const vector<string> &transform, const Point &transform_origin);
        void draw(PNGImage &img) const override;
        Color get_fill() const {return fill;};
        Point get_center() const {return center;};
        Point get_radius() const {return radius;};
        virtual SVGElement* copy() const override;

    private:
        Color fill;
        Point center;
        Point radius;
    };
    
    // definir classe Circle
    class Circle : public Ellipse
    {
    public:
        // Construtor para a class Circle
        Circle(const Color &fill, const Point &center, const Point &radius, const vector<string> &id, const vector<string> &transform, const Point &transform_origin);
        void draw(PNGImage &img) const override;
        virtual SVGElement* copy() const override;
    };

    // definir classe Polyline
    class Polyline : public SVGElement
    {
    public:
        // Construtor para a class Polyline
        Polyline(const Color &stroke, const std::string &points, const vector<string> &id, const vector<string> &transform, const Point &transform_origin);
        void draw(PNGImage &img) const override;
        Color get_stroke() const {return stroke;};
        string get_points() const {return points;};
        virtual SVGElement* copy() const override;

    private:
        Color stroke;
        //! @param points string que contém uma sequência de coordenadas XY separadas por vírgulas
        std::string points;
    };

    // definir classe Line
    class Line : public Polyline
    {
    public:
        // Construtor para a class Line
        Line(const Color &stroke, const string points, const vector<string> &id, const vector<string> &transform, const Point &transform_origin);
        void draw(PNGImage &img) const override;
        virtual SVGElement* copy() const override;
    };

    // definir classe Polygon
    class Polygon : public SVGElement
    {
    public:
        // Construtor para a classe Polygon
        Polygon(const Color &fill, const std::string &points1, const vector<string> &id, const vector<string> &transform, const Point &transform_origin);
        void draw(PNGImage &img) const override;
        Color get_fill() const {return fill;};
        string get_points1() const {return points1;};
        virtual SVGElement* copy() const override;

    private:
        Color fill;
        //! @param points1 string que contém uma sequência de coordenadas XY separadas por vírgulas
        std::string points1;
    };

    // definir classe Rectangle
    class Rectangle : public Polygon
    {
    public:
        // Construtor para a class Rectangle
        Rectangle(const Color &fill, const string &points1, const vector<string> &id, const vector<string> &transform, const Point &transform_origin);
        void draw(PNGImage &img) const override;
        virtual SVGElement* copy() const override;
    };
}

#endif
//! @file shape.hpp
#ifndef __svg_SVGElements_hpp__
#define __svg_SVGElements_hpp__


#include "Color.hpp"
#include "Point.hpp"
#include "PNGImage.hpp"
#include <map>

using namespace std;

namespace svg
{
    class SVGElement
    {

    public:
        SVGElement(const vector<string> &id, const vector<string> &transform, const Point &transform_origin);
        vector<string> get_id() const;
        vector<string> get_transform() const;
        Point get_transform_origin() const;
        void update(const vector<string> &x, const vector<string> &y, const Point &z);
        virtual ~SVGElement();
        virtual SVGElement* copy() const = 0;
        virtual void draw(PNGImage &img) const = 0;
    private:
        //! @param id vários id's associados a um elemento para serem usados no use
        vector<string> id;
        //! @param transform strings com os vários transforms aplicados a um elemento
        vector<string> transform;
        Point transform_origin;
    };

    // Declaration of namespace functions
    // readSVG -> implement it in readSVG.cpp
    // convert -> already given (DO NOT CHANGE) in convert.cpp

    void readSVG(const std::string &svg_file,
                 Point &dimensions,
                 std::vector<SVGElement *> &svg_elements);
    void convert(const std::string &svg_file,
                 const std::string &png_file);

    class Ellipse : public SVGElement
    {
    public:
        // Construtor para a class Ellipse
        Ellipse(const Color &fill, const Point &center, const Point &radius, const vector<string> &id, const vector<string> &transform, const Point &transform_origin);
        void draw(PNGImage &img) const override;
        Color get_fill() const {return fill;};
        Point get_center() const {return center;};
        Point get_radius() const {return radius;};
        virtual SVGElement* copy() const override;

    private:
        Color fill;
        Point center;
        Point radius;
    };
    
    // definir classe Circle
    class Circle : public Ellipse
    {
    public:
        // Construtor para a class Circle
        Circle(const Color &fill, const Point &center, const Point &radius, const vector<string> &id, const vector<string> &transform, const Point &transform_origin);
        void draw(PNGImage &img) const override;
        virtual SVGElement* copy() const override;
    };

    // definir classe Polyline
    class Polyline : public SVGElement
    {
    public:
        // Construtor para a class Polyline
        Polyline(const Color &stroke, const std::string &points, const vector<string> &id, const vector<string> &transform, const Point &transform_origin);
        void draw(PNGImage &img) const override;
        Color get_stroke() const {return stroke;};
        string get_points() const {return points;};
        virtual SVGElement* copy() const override;

    private:
        Color stroke;
        //! @param points string que contém uma sequência de coordenadas XY separadas por vírgulas
        std::string points;
    };

    // definir classe Line
    class Line : public Polyline
    {
    public:
        // Construtor para a class Line
        Line(const Color &stroke, const string points, const vector<string> &id, const vector<string> &transform, const Point &transform_origin);
        void draw(PNGImage &img) const override;
        virtual SVGElement* copy() const override;
    };

    // definir classe Polygon
    class Polygon : public SVGElement
    {
    public:
        // Construtor para a classe Polygon
        Polygon(const Color &fill, const std::string &points1, const vector<string> &id, const vector<string> &transform, const Point &transform_origin);
        void draw(PNGImage &img) const override;
        Color get_fill() const {return fill;};
        string get_points1() const {return points1;};
        virtual SVGElement* copy() const override;

    private:
        Color fill;
        //! @param points1 string que contém uma sequência de coordenadas XY separadas por vírgulas
        std::string points1;
    };

    // definir classe Rectangle
    class Rectangle : public Polygon
    {
    public:
        // Construtor para a class Rectangle
        Rectangle(const Color &fill, const string &points1, const vector<string> &id, const vector<string> &transform, const Point &transform_origin);
        void draw(PNGImage &img) const override;
        virtual SVGElement* copy() const override;
    };
}

#endif
//! @file shape.hpp
#ifndef __svg_SVGElements_hpp__
#define __svg_SVGElements_hpp__


#include "Color.hpp"
#include "Point.hpp"
#include "PNGImage.hpp"
#include <map>

using namespace std;

namespace svg
{
    class SVGElement
    {

    public:
        SVGElement(const vector<string> &id, const vector<string> &transform, const Point &transform_origin);
        vector<string> get_id() const;
        vector<string> get_transform() const;
        Point get_transform_origin() const;
        void update(const vector<string> &x, const vector<string> &y, const Point &z);
        virtual ~SVGElement();
        virtual SVGElement* copy() const = 0;
        virtual void draw(PNGImage &img) const = 0;
    private:
        //! @param id vários id's associados a um elemento para serem usados no use
        vector<string> id;
        //! @param transform strings com os vários transforms aplicados a um elemento
        vector<string> transform;
        Point transform_origin;
    };

    // Declaration of namespace functions
    // readSVG -> implement it in readSVG.cpp
    // convert -> already given (DO NOT CHANGE) in convert.cpp

    void readSVG(const std::string &svg_file,
                 Point &dimensions,
                 std::vector<SVGElement *> &svg_elements);
    void convert(const std::string &svg_file,
                 const std::string &png_file);

    class Ellipse : public SVGElement
    {
    public:
        // Construtor para a class Ellipse
        Ellipse(const Color &fill, const Point &center, const Point &radius, const vector<string> &id, const vector<string> &transform, const Point &transform_origin);
        void draw(PNGImage &img) const override;
        Color get_fill() const {return fill;};
        Point get_center() const {return center;};
        Point get_radius() const {return radius;};
        virtual SVGElement* copy() const override;

    private:
        Color fill;
        Point center;
        Point radius;
    };
    
    // definir classe Circle
    class Circle : public Ellipse
    {
    public:
        // Construtor para a class Circle
        Circle(const Color &fill, const Point &center, const Point &radius, const vector<string> &id, const vector<string> &transform, const Point &transform_origin);
        void draw(PNGImage &img) const override;
        virtual SVGElement* copy() const override;
    };

    // definir classe Polyline
    class Polyline : public SVGElement
    {
    public:
        // Construtor para a class Polyline
        Polyline(const Color &stroke, const std::string &points, const vector<string> &id, const vector<string> &transform, const Point &transform_origin);
        void draw(PNGImage &img) const override;
        Color get_stroke() const {return stroke;};
        string get_points() const {return points;};
        virtual SVGElement* copy() const override;

    private:
        Color stroke;
        //! @param points string que contém uma sequência de coordenadas XY separadas por vírgulas
        std::string points;
    };

    // definir classe Line
    class Line : public Polyline
    {
    public:
        // Construtor para a class Line
        Line(const Color &stroke, const string points, const vector<string> &id, const vector<string> &transform, const Point &transform_origin);
        void draw(PNGImage &img) const override;
        virtual SVGElement* copy() const override;
    };

    // definir classe Polygon
    class Polygon : public SVGElement
    {
    public:
        // Construtor para a classe Polygon
        Polygon(const Color &fill, const std::string &points1, const vector<string> &id, const vector<string> &transform, const Point &transform_origin);
        void draw(PNGImage &img) const override;
        Color get_fill() const {return fill;};
        string get_points1() const {return points1;};
        virtual SVGElement* copy() const override;

    private:
        Color fill;
        //! @param points1 string que contém uma sequência de coordenadas XY separadas por vírgulas
        std::string points1;
    };

    // definir classe Rectangle
    class Rectangle : public Polygon
    {
    public:
        // Construtor para a class Rectangle
        Rectangle(const Color &fill, const string &points1, const vector<string> &id, const vector<string> &transform, const Point &transform_origin);
        void draw(PNGImage &img) const override;
        virtual SVGElement* copy() const override;
    };
}

#endif

