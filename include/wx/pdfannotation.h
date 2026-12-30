///////////////////////////////////////////////////////////////////////////////
// Name:        pdfannotation.h
// Purpose:
// Author:      Ulrich Telle
// Created:     2009-06-24
// Copyright:   (c) Ulrich Telle
// Licence:     wxWindows licence
///////////////////////////////////////////////////////////////////////////////

/// \file pdfannotation.h Interface of the wxPdfAnnotation class

#ifndef _PDF_ANNOTATION_H_
#define _PDF_ANNOTATION_H_

// wxWidgets headers
#include <wx/string.h>

// wxPdfDocument headers
#include "wx/pdfdocdef.h"

/// Class representing text annotations.
class WXDLLIMPEXP_PDFDOC wxPdfAnnotation
{
public:
  /// Constructor for text annotation
  /**
  * Use this constructor to create a text annotation.
  * \param x X offset of the annotation
  * \param y Y offset of the annotation
  * \param text annotation text
  */
  wxPdfAnnotation(double x, double y, const wxString& text);

  /// Constructor for text annotation of an area
  /**
  * Use this constructor to create a text annotation of a rectangular area.
  * \param x X offset of the area
  * \param y Y offset of the area
  * \param w width of the area
  * \param h height of the area
  * \param text annotation text
  */
  wxPdfAnnotation(double x, double y, double w, double h, const wxString& text);

  /// Copy constructor
  /**
  * \param annotation The annotation to copy
  */
  wxPdfAnnotation(const wxPdfAnnotation& annotation);

  /// Destructor
  virtual ~wxPdfAnnotation() {}

  /// Get the X offset of the annotation
  /**
  * \return The X offset
  */
  double GetX() const { return m_x; }

  /// Get the Y offset of the annotation
  /**
  * \return The Y offset
  */
  double GetY() const { return m_y; }

  /// Get the width of the annotated area
  /**
  * \return The width, or 0 if the annotation has no area
  */
  double GetWidth() const { return m_w; }

  /// Get the height of the annotated area
  /**
  * \return The height, or 0 if the annotation has no area
  */
  double GetHeight() const { return m_h; }

  /// Check whether the annotation belongs to an area
  /**
  * \return TRUE if the annotation belongs to an area, FALSE if it is shown as a symbol
  */
  bool HasArea() const { return m_w > 0 && m_h > 0; }

  /// Get the text of the annotation
  /**
  * \return The annotation text
  */
  wxString GetText() const { return m_text; }

private:
  double   m_x;     ///< X offset of the annotation
  double   m_y;     ///< Y offset of the annotation
  double   m_w;     ///< Width of the annotated area
  double   m_h;     ///< Height of the annotated area
  wxString m_text;  ///< Annotation text
};

#endif
