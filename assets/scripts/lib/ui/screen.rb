# The screen itself.
module Screen
  def self.width;  Native::UI.screen_width;  end
  def self.height; Native::UI.screen_height; end

  # Shows a node (usually a Group holding a whole scene) as the screen.
  def self.show(node)
    @shown = node
    Native::UI.show(node.id)
  end

  def self.shown
    @shown
  end

  # Opens every font size the shown screen will need, now rather than when
  # first drawn (slow on the tablet): each TextBox's size (hidden ones too),
  # whatever a node says it will need later (a `font_sizes` method, e.g. for
  # rows it builds when data arrives), and `extra` (e.g. for modals that
  # aren't built yet). Returns how many sizes.
  def self.preload_fonts(*extra)
    sizes = extra.flatten
    @shown.each_node do |node|
      sizes << node.size if node.is_a?(TextBox)
      sizes.concat(node.font_sizes) if node.respond_to?(:font_sizes)
    end
    sizes = sizes.uniq
    sizes.each { |size| Native::UI.preload_font(size) }
    sizes.size
  end
end
